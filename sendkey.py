#!/usr/bin/env python3
import socket, subprocess, time

# Grab clipboard (swap to ["xclip", "-o", "-selection", "clipboard"] on X11)
text = subprocess.check_output(["wl-paste", "--no-newline"]).decode("utf-8", errors="ignore")

# Map common ASCII characters to QEMU sendkey names
KEYMAP = {
    ' ': 'spc', '\n': 'ret', '\t': 'tab', '-': 'minus', '=': 'equal',
    '[': 'bracket_left', ']': 'bracket_right', ';': 'semicolon',
    '\'': 'apostrophe', '`': 'grave_accent', '\\': 'backslash',
    ',': 'comma', '.': 'dot', '/': 'slash',
    '!': 'shift-1', '@': 'shift-2', '#': 'shift-3', '$': 'shift-4',
    '%': 'shift-5', '^': 'shift-6', '&': 'shift-7', '*': 'shift-8',
    '(': 'shift-9', ')': 'shift-0', '_': 'shift-minus', '+': 'shift-equal',
    '{': 'shift-bracket_left', '}': 'shift-bracket_right', ':': 'shift-semicolon',
    '"': 'shift-apostrophe', '~': 'shift-grave_accent', '|': 'shift-backslash',
    '<': 'shift-comma', '>': 'shift-dot', '?': 'shift-slash',
}

s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
s.connect("/tmp/qemu-mon.sock")

for ch in text:
    if 'a' <= ch <= 'z':
        key = ch
    elif 'A' <= ch <= 'Z':
        key = f"shift-{ch.lower()}"
    elif '0' <= ch <= '9':
        key = ch
    elif ch in KEYMAP:
        key = KEYMAP[ch]
    else:
        continue
    # Default hold time is 100ms; pass "1" (1ms) to flood the PS/2 buffer fast
    s.sendall(f"sendkey {key} 1\n".encode())
    time.sleep(0.004)

s.close()

