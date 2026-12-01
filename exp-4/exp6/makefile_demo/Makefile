CC      = gcc
AS      = as
CFLAGS  = -Wall -O2
LIBS    = home/user/lib/libm.so
LDFLAGS = -Wl,-rpath,'$$ORIGIN/home/user/lib'

OBJS    = a.o b.o c.o d.o assmb.o

.PHONY: all clean

all: prog

prog: $(OBJS) $(LIBS)
	$(CC) $(OBJS) $(LIBS) $(LDFLAGS) -o $@

a.o: a.c
	$(CC) $(CFLAGS) -c a.c -o $@

b.o: b.c defs.h
	$(CC) $(CFLAGS) -c b.c -o $@

c.o: c.c
	$(CC) $(CFLAGS) -c c.c -o $@

d.o: d.c defs.h
	$(CC) $(CFLAGS) -c d.c -o $@

assmb.o: assmb.s
	$(AS) assmb.s -o $@

clean:
	rm -f $(OBJS) prog
