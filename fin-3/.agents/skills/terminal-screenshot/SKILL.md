---
name: terminal-screenshot
description: >-
  Run real commands in a Linux pseudo-terminal (PTY) and render the terminal
  session into a crisp, pure-black, borderless Alacritty-style PNG screenshot
  with a Fish-shell prompt (`lin@linPhix ~/D/d/l/exp-4 (main)>`). Use this
  skill whenever the user asks to take a terminal screenshot, capture command
  or program execution output as an image, or generate terminal figures for
  lab reports.
---

# Terminal Screenshot (Alacritty + Fish Style)

Generates high-DPI (`2x`), borderless, pure-black (`#000000`) terminal screenshots matching Alacritty's default 16-color palette, `Maple Mono NF CN` font, and Fish's default prompt (`lin@linPhix ~/D/d/l/exp-4 (main)> `). Uses only Python 3's standard library, `chromium`, and `ffmpeg` (for cropping short windows cleanly; no third-party Python packages required).

## Helper Script

- [termshot.py](./scripts/termshot.py)

## Usage

### 1. Execute Commands in a Real PTY and Capture Screenshot

Run one or more commands sequentially in a real PTY (preserving ANSI colors) and save the rendered terminal screenshot:

```bash
python3 .agents/skills/terminal-screenshot/scripts/termshot.py \
  -o output.png \
  --cwd /home/lin/Documents/draft/linux_exp/exp-4 \
  "gcc -g badprog.c -o badprog" \
  "./badprog"
```

### 2. Render Interactive Sessions (e.g., `gdb`, stdin-driven programs)

When capturing an interactive session (such as `gdb` debugging or a program reading from stdin), run the session first (e.g., via `gdb --batch`, PTY script, or captured ANSI log), format the prompt lines if needed, and render the raw ANSI text directly:

```bash
python3 .agents/skills/terminal-screenshot/scripts/termshot.py \
  -o gdb_session.png \
  --cwd /home/lin/Documents/draft/linux_exp/exp-4 \
  --render-raw session.ansi
```

Pass `--render-raw -` to read raw ANSI text from stdin.

## Common Options

| Option | Default | Description |
| :--- | :--- | :--- |
| `-o`, `--output` | *(required)* | Output PNG path |
| `--cwd` | current working directory | Directory used to execute commands and compute the Fish-abbreviated prompt path (`prompt_pwd` rule: `~` for `$HOME`, 1-char parent dirs, full basename) |
| `--user` | `$USER` (`lin`) | Username in prompt |
| `--host` | `linPhix` | Hostname in prompt |
| `--git-branch` | auto-detect, fallback `main` | Git branch shown in parentheses; pass `""` to omit |
| `--cols` | `96` | Maximum terminal columns before wrapping |
| `--scale` | `2` | Chromium device scale factor (DPI multiplier) |
| `--no-trailing-prompt` | `false` | Omit the final idle prompt and block cursor |
| `--render-raw` | `None` | Render raw ANSI text from a file path (or `-` for stdin) |

## Verification

After generating a PNG:
1. Confirm the command exited with code `0` and the output file exists.
2. Inspect the generated PNG with `read_file` to verify there is no text clipping, broken wrapping, missing Chinese glyphs, or unintended artifacts.
