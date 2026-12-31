# The network protocol of edpJoy

How edpJoyDS 0.7.1 talks to an edpJoy server, so that a server or a client can be written from this page. The DS side is read from the source
(`src/joypad_page.cpp`, `src/net.cpp`). The server side was read in one program only, `edpJoyRPI062_noX11` 0.6.2 for the Raspberry Pi;
what is known from there is marked **RPi**. The Windows, Debian, Mac and Android servers were not looked at.

## Connection

- An address is `host`, `host:port` or `http://host:port/path`; without a port it is 40. Protocol and path are not used. **RPi**: port 2001 is joystick 1, 2002 is joystick 2, TCP and UDP on the same number.
- The DS opens a TCP connection to it, then a UDP socket. Input goes by UDP to the same address and port.
- Up to four servers can be connected. Input goes to the chosen one, or to all.
- **RPi**: the server reads the TCP connection three bytes at a time and ignores what it says; when it closes, the DS is gone.
- There is no greeting, no answer and no acknowledgement; the DS never reads from either socket.

## Input: UDP, five bytes

| Byte 0 | What | Bytes 1 to 4 |
|---|---|---|
| `a` | buttons | four bytes of bits, below |
| `b` | circle pad (stick 1) | flags, \|x\|, \|y\|, unused |
| `c` | c-stick (stick 2) | flags, \|x\|, \|y\|, unused |
| `d` | mouse movement | flags, \|x\|, \|y\|, unused |
| `z` | **RPi**: the server closes the connection. The DS never sends it | |

The unused byte is never written, so it is whatever the memory held (usually 0): ignore it.

A packet is sent when its value changes, and again every so many frames (60 a second) as set by "respons": 60, 6, 3, 2 or 1 for the levels 1 to 5.
When the DS connects or leaves, it sends `a` with no button, both sticks and the mouse at 0.

**Flags of the sticks and the mouse:** 0x01 x is negative (left), 0x02 y is negative (down).

- `b`: 0x10 the cross stands for the circle pad and is pressed; 0x80 the pad is let go with R ("untouch by R1"; x and y are 0 then).
- `d`: 0x80 the movement comes from the gyroscope.

**Sizes.** The DS has no sticks, so keys stand for them: 156 for one direction, 110 for both of a diagonal. The c-stick and the mouse from Y X B A have three speeds: 55 (39), 85 (60), 156 (110).

### The button bits

"invert" (on the DS: hold it the other way round) swaps the cross with X B Y A, L with R and the mouse buttons; mode 1 also swaps the two sticks. In both modes x and y change their sign.

| Key | Byte | Normal | Inverted |
|---|---|---|---|
| Up, Down, Left, Right | 1 | 0x80, 0x40, 0x20, 0x10 | 0x04, 0x02, 0x01, 0x08 |
| Y, B, X, A | 1 | 0x08, 0x04, 0x02, 0x01 | 0x10, 0x80, 0x40, 0x20 |
| L, R | 2 | 0x80, 0x40 | 0x40, 0x80 |
| Select, Start | 2 | 0x20, 0x10 | the same |
| left, right mouse button (on the screen) | 2 | 0x08, 0x04 | 0x04, 0x08 |
| Start + Up, Down, Left, Right | 3 | 0x80, 0x40, 0x20, 0x10 | the same |
| Select + Up, Down, Left, Right | 3 | 0x08, 0x04, 0x02, 0x01 | the same |

- Byte 3 is used with "12..-=" on: the eight pairs type `1 2 .. - =` on the PC, and neither key of the pair is sent as itself.
- Byte 4 is meant to be 0. The program can put a 1 or 2 there, but nothing ever sets that.
- Keys that stand for a stick or the mouse are not sent as buttons. With the mouse on Y X B A, holding L or R stops the mouse. The four were meant to be buttons again then, but the program asks for L and R before it has read them, so they do nothing.

## Recording and playing

The DS has two recorders, with the files `/edicpop/record1.dat` and `/edicpop/record2.dat`. A record is 7 bytes: the frame number (4 bytes, low byte first) and the first three bytes of the button packet at that
frame. Played, those three bytes go out by UDP to server 1 at their frame; at the end the file starts again.

A recorder can also be kept by the server. The DS then sends over TCP to server 1: `c00` record, `c01` stop recording, `c02` play, `c03` stop playing, each with a line feed.
After `c02` and `c03` two stray bytes follow the line feed (a slip: three bytes are sent of a text of one).
Nothing in 0.7.1 switches this on, and **RPi** ignores it.
