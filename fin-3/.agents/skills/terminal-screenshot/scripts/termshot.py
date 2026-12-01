#!/usr/bin/env python3
"""Run real commands in a PTY (or read raw ANSI text) and render an Alacritty-style PNG screenshot."""

import argparse
import fcntl
import html
import os
import pty
import re
import select
import struct
import subprocess
import sys
import tempfile
import termios
import unicodedata

# Alacritty 0.13+ default 16-color palette (pure black background)
PALETTE_16 = [
    "#181818", "#ac4242", "#90a959", "#f4bf75",
    "#6a9fb5", "#aa759f", "#75b5aa", "#d8d8d8",
    "#6b6b6b", "#c55555", "#aac474", "#feca88",
    "#82b8c8", "#c28cb8", "#93d3c3", "#f8f8f8",
]

DEFAULT_FG = "#d8d8d8"
DEFAULT_BG = "#000000"


def xterm256_to_hex(n: int) -> str:
    if 0 <= n < 16:
        return PALETTE_16[n]
    if 16 <= n <= 231:
        n -= 16
        r = (n // 36) % 6
        g = (n // 6) % 6
        b = n % 6
        levels = [0, 95, 135, 175, 215, 255]
        return f"#{levels[r]:02x}{levels[g]:02x}{levels[b]:02x}"
    if 232 <= n <= 255:
        v = 8 + (n - 232) * 10
        return f"#{v:02x}{v:02x}{v:02x}"
    return DEFAULT_FG


def fish_prompt_pwd(cwd: str) -> str:
    """Abbreviate path using fish's prompt_pwd rule (e.g. /home/lin/Documents/draft/linux_exp/exp-4 -> ~/D/d/l/exp-4)."""
    home = os.path.expanduser("~")
    if cwd == home:
        return "~"
    prefix = ""
    rest = cwd
    if cwd.startswith(home + "/"):
        prefix = "~/"
        rest = cwd[len(home) + 1 :]
    elif cwd.startswith("/"):
        prefix = "/"
        rest = cwd[1:]

    parts = [p for p in rest.split("/") if p]
    if not parts:
        return prefix.rstrip("/") or "/"
    short = []
    for p in parts[:-1]:
        if p.startswith(".") and len(p) > 1:
            short.append(p[:2])
        else:
            short.append(p[:1])
    short.append(parts[-1])
    return prefix + "/".join(short)


def detect_git_branch(cwd: str, fallback: str = "main") -> str:
    try:
        res = subprocess.run(
            ["git", "rev-parse", "--abbrev-ref", "HEAD"],
            cwd=cwd,
            capture_output=True,
            text=True,
            timeout=2,
        )
        if res.returncode == 0 and res.stdout.strip():
            return res.stdout.strip()
    except Exception:
        pass
    return fallback


def highlight_fish_cmd(cmd: str) -> str:
    """Apply subtle default fish-shell syntax highlighting to a command line."""
    token_re = re.compile(r'("[^"]*"|\'[^\']*\'|\|\||&&|[|;]|>>|2>&1|[<>]|\s+|[^\s|;&<>]+)')
    tokens = token_re.findall(cmd)
    out = []
    expect_cmd = True
    for tok in tokens:
        if tok.isspace():
            out.append(tok)
        elif tok in ("|", "||", "&&", ";"):
            out.append(f"\x1b[96m{tok}\x1b[0m")
            expect_cmd = True
        elif tok in (">", ">>", "<", "2>&1"):
            out.append(f"\x1b[1;36m{tok}\x1b[0m")
        elif (tok.startswith('"') and tok.endswith('"')) or (tok.startswith("'") and tok.endswith("'")):
            out.append(f"\x1b[33m{tok}\x1b[0m")
            expect_cmd = False
        elif expect_cmd:
            out.append(tok)
            expect_cmd = False
        else:
            out.append(f"\x1b[36m{tok}\x1b[0m")
    return "".join(out)


def build_prompt(user: str, host: str, cwd: str, git_branch: str) -> str:
    short_cwd = fish_prompt_pwd(cwd)
    branch_part = f" ({git_branch})" if git_branch else ""
    return (
        f"\x1b[92m{user}\x1b[0m@{host} "
        f"\x1b[32m{short_cwd}\x1b[0m{branch_part}> "
    )


def run_in_pty(cmd: str, cwd: str, cols: int = 96, rows: int = 40, stdin_text: str | None = None) -> str:
    master_fd, slave_fd = pty.openpty()
    winsize = struct.pack("HHHH", rows, cols, 0, 0)
    fcntl.ioctl(slave_fd, termios.TIOCSWINSZ, winsize)

    env = os.environ.copy()
    env["TERM"] = "xterm-256color"
    env["COLORTERM"] = "truecolor"
    env["COLUMNS"] = str(cols)
    env["LINES"] = str(rows)
    env["LANG"] = env.get("LANG", "C.UTF-8")

    proc = subprocess.Popen(
        ["/bin/bash", "-c", cmd],
        cwd=cwd,
        stdin=slave_fd,
        stdout=slave_fd,
        stderr=slave_fd,
        env=env,
        close_fds=True,
    )
    os.close(slave_fd)

    if stdin_text is not None:
        os.write(master_fd, stdin_text.encode("utf-8"))

    chunks = []
    while True:
        rlist, _, _ = select.select([master_fd], [], [], 0.1)
        if master_fd in rlist:
            try:
                data = os.read(master_fd, 4096)
                if not data:
                    break
                chunks.append(data)
            except OSError:
                break
        elif proc.poll() is not None:
            while True:
                r2, _, _ = select.select([master_fd], [], [], 0.05)
                if not r2:
                    break
                try:
                    data = os.read(master_fd, 4096)
                    if not data:
                        break
                    chunks.append(data)
                except OSError:
                    break
            break

    os.close(master_fd)
    proc.wait()
    return b"".join(chunks).decode("utf-8", errors="replace")


OSC_RE = re.compile(r"\x1b\][^\x07\x1b]*(?:\x07|\x1b\\)")
CSI_RE = re.compile(r"\x1b\[([0-9;?]*)([A-Za-z])")


def display_width(s: str) -> int:
    w = 0
    for ch in s:
        if unicodedata.east_asian_width(ch) in ("W", "F"):
            w += 2
        else:
            w += 1
    return w


def ansi_to_html_lines(raw: str) -> tuple[list[str], list[int]]:
    """Convert raw ANSI text into HTML lines and per-line display widths."""
    text = OSC_RE.sub("", raw)
    text = text.replace("\r\n", "\n")

    processed_lines = []
    for line in text.split("\n"):
        if "\r" in line:
            parts = line.split("\r")
            line = parts[-1] if parts[-1] else (parts[-2] if len(parts) >= 2 else "")
        processed_lines.append(line)

    while processed_lines and processed_lines[-1] == "":
        processed_lines.pop()

    fg = None
    bg = None
    bold = False
    dim = False
    italic = False
    underline = False
    inverse = False

    html_lines = []
    line_widths = []

    def open_span() -> str:
        eff_fg = bg if inverse else fg
        eff_bg = fg if inverse else bg
        if inverse:
            eff_fg = eff_fg or DEFAULT_BG
            eff_bg = eff_bg or DEFAULT_FG
        styles = []
        if eff_fg:
            styles.append(f"color:{eff_fg}")
        if eff_bg:
            styles.append(f"background:{eff_bg}")
        if bold:
            styles.append("font-weight:700")
        if dim:
            styles.append("opacity:0.7")
        if italic:
            styles.append("font-style:italic")
        if underline:
            styles.append("text-decoration:underline")
        if not styles:
            return ""
        return f'<span style="{";".join(styles)}">'

    for line in processed_lines:
        out = []
        pos = 0
        plain_width = 0
        for m in CSI_RE.finditer(line):
            chunk = line[pos : m.start()]
            if chunk:
                plain_width += display_width(chunk)
                sp = open_span()
                escaped = html.escape(chunk)
                out.append(f"{sp}{escaped}</span>" if sp else escaped)
            pos = m.end()
            params_str, cmd = m.group(1), m.group(2)
            if cmd != "m":
                continue
            params = [int(p) if p else 0 for p in params_str.split(";")] if params_str else [0]
            i = 0
            while i < len(params):
                code = params[i]
                if code == 0:
                    fg = bg = None
                    bold = dim = italic = underline = inverse = False
                elif code == 1:
                    bold = True
                elif code == 2:
                    dim = True
                elif code == 3:
                    italic = True
                elif code == 4:
                    underline = True
                elif code == 7:
                    inverse = True
                elif code == 22:
                    bold = dim = False
                elif code == 23:
                    italic = False
                elif code == 24:
                    underline = False
                elif code == 27:
                    inverse = False
                elif 30 <= code <= 37:
                    fg = PALETTE_16[code - 30 + (8 if bold else 0)]
                elif code == 39:
                    fg = None
                elif 40 <= code <= 47:
                    bg = PALETTE_16[code - 40]
                elif code == 49:
                    bg = None
                elif 90 <= code <= 97:
                    fg = PALETTE_16[code - 90 + 8]
                elif 100 <= code <= 107:
                    bg = PALETTE_16[code - 100 + 8]
                elif code in (38, 48):
                    is_fg = code == 38
                    if i + 2 < len(params) and params[i + 1] == 5:
                        color = xterm256_to_hex(params[i + 2])
                        if is_fg:
                            fg = color
                        else:
                            bg = color
                        i += 2
                    elif i + 4 < len(params) and params[i + 1] == 2:
                        r, g, b = params[i + 2], params[i + 3], params[i + 4]
                        color = f"#{r:02x}{g:02x}{b:02x}"
                        if is_fg:
                            fg = color
                        else:
                            bg = color
                        i += 4
                i += 1

        tail = line[pos:]
        if tail:
            plain_width += display_width(tail)
            sp = open_span()
            escaped = html.escape(tail)
            out.append(f"{sp}{escaped}</span>" if sp else escaped)

        line_widths.append(plain_width)
        html_lines.append("".join(out) or " ")

    return html_lines, line_widths


def render_png(
    ansi_text: str,
    output_png: str,
    cols: int = 96,
    scale: int = 2,
) -> None:
    html_lines, line_widths = ansi_to_html_lines(ansi_text)
    max_cols = max(line_widths) if line_widths else 80

    font_size = 14
    line_height = 20
    char_width = 8.45
    content_cols = max(min(max(max_cols + 2, 76), cols), 64)

    total_visual_lines = 0
    for w in line_widths:
        total_visual_lines += max(1, (w + content_cols - 1) // content_cols)

    pad_x = 14
    pad_y = 12
    win_width = int(content_cols * char_width) + pad_x * 2
    win_height = total_visual_lines * line_height + pad_y * 2
    # Chromium --headless=new clips viewport when window height is very small (< ~200px)
    browser_height = max(win_height, 280)

    body_html = "\n".join(html_lines)
    doc = f"""<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<style>
  * {{ box-sizing: border-box; margin: 0; padding: 0; }}
  html, body {{
    width: {win_width}px;
    height: {browser_height}px;
    background: {DEFAULT_BG};
    overflow: hidden;
  }}
  pre.terminal {{
    width: 100%;
    padding: {pad_y}px {pad_x}px;
    background: {DEFAULT_BG};
    font-family: "Maple Mono NF CN", "Liberation Mono", monospace;
    font-size: {font_size}px;
    line-height: {line_height}px;
    color: {DEFAULT_FG};
    white-space: pre-wrap;
    word-break: break-all;
    tab-size: 8;
    -webkit-font-smoothing: antialiased;
  }}
</style>
</head>
<body><pre class="terminal">{body_html}</pre></body>
</html>
"""

    with tempfile.TemporaryDirectory(prefix="termshot_") as tmpdir:
        html_path = os.path.join(tmpdir, "term.html")
        with open(html_path, "w", encoding="utf-8") as f:
            f.write(doc)

        xdg_cfg = os.path.join(tmpdir, "xdg-config")
        xdg_cache = os.path.join(tmpdir, "xdg-cache")
        profile = os.path.join(tmpdir, "profile")
        os.makedirs(xdg_cfg, exist_ok=True)
        os.makedirs(xdg_cache, exist_ok=True)
        os.makedirs(profile, exist_ok=True)

        env = os.environ.copy()
        env["HOME"] = tmpdir
        env["XDG_CONFIG_HOME"] = xdg_cfg
        env["XDG_CACHE_HOME"] = xdg_cache

        abs_out = os.path.abspath(output_png)
        raw_png = os.path.join(tmpdir, "raw.png") if browser_height > win_height else abs_out

        cmd = [
            "chromium",
            "--headless=new",
            "--no-sandbox",
            "--disable-gpu",
            "--disable-dev-shm-usage",
            "--disable-crash-reporter",
            "--hide-scrollbars",
            f"--user-data-dir={profile}",
            f"--window-size={win_width},{browser_height}",
            f"--force-device-scale-factor={scale}",
            f"--screenshot={raw_png}",
            f"file://{html_path}",
        ]
        res = subprocess.run(cmd, env=env, capture_output=True, text=True)
        if res.returncode != 0:
            sys.stderr.write(res.stderr)
            raise RuntimeError(f"chromium exited with {res.returncode}")

        if browser_height > win_height:
            crop_w = win_width * scale
            crop_h = win_height * scale
            crop_res = subprocess.run(
                [
                    "ffmpeg",
                    "-y",
                    "-v",
                    "error",
                    "-i",
                    raw_png,
                    "-vf",
                    f"crop={crop_w}:{crop_h}:0:0",
                    abs_out,
                ],
                capture_output=True,
                text=True,
            )
            if crop_res.returncode != 0:
                sys.stderr.write(crop_res.stderr)
                raise RuntimeError(f"ffmpeg crop exited with {crop_res.returncode}")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Execute commands in a PTY (or render raw ANSI text) into an Alacritty-style PNG screenshot."
    )
    parser.add_argument("-o", "--output", required=True, help="Output PNG file path")
    parser.add_argument("--cwd", default=os.getcwd(), help="Working directory for commands and prompt")
    parser.add_argument("--user", default=os.environ.get("USER", "lin"), help="Prompt username")
    parser.add_argument("--host", default="linPhix", help="Prompt hostname")
    parser.add_argument(
        "--git-branch",
        default=None,
        help="Git branch shown in prompt (auto-detected with fallback 'main'; pass '' to hide)",
    )
    parser.add_argument("--cols", type=int, default=96, help="Max terminal columns")
    parser.add_argument("--scale", type=int, default=2, help="Device scale factor (DPI multiplier)")
    parser.add_argument("--no-trailing-prompt", action="store_true", help="Omit final idle prompt with cursor")
    parser.add_argument(
        "--render-raw",
        default=None,
        help="Render raw ANSI text from file path (or '-' for stdin) instead of running commands",
    )
    parser.add_argument("commands", nargs="*", help="Shell commands to run sequentially in a PTY")
    args = parser.parse_args()

    cwd = os.path.abspath(args.cwd)
    git_branch = detect_git_branch(cwd, fallback="main") if args.git_branch is None else args.git_branch
    prompt = build_prompt(args.user, args.host, cwd, git_branch)

    if args.render_raw is not None:
        if args.render_raw == "-":
            raw = sys.stdin.read()
        else:
            with open(args.render_raw, "r", encoding="utf-8", errors="replace") as f:
                raw = f.read()
        if not args.no_trailing_prompt:
            if raw and not raw.endswith("\n"):
                raw += "\n"
            raw += f"{prompt}\x1b[7m \x1b[0m"
        render_png(raw, args.output, cols=args.cols, scale=args.scale)
        return

    if not args.commands:
        parser.error("Provide at least one command or use --render-raw")

    session_parts = []
    for cmd in args.commands:
        session_parts.append(f"{prompt}{highlight_fish_cmd(cmd)}\n")
        out = run_in_pty(cmd, cwd=cwd, cols=args.cols)
        if out:
            if not out.endswith("\n"):
                out += "\n"
            session_parts.append(out)

    if not args.no_trailing_prompt:
        session_parts.append(f"{prompt}\x1b[7m \x1b[0m")

    render_png("".join(session_parts), args.output, cols=args.cols, scale=args.scale)


if __name__ == "__main__":
    main()
