*This project has been created as part of the 42 curriculum by \<moashraf\>.*
# minitalk
## Description
**minitalk** is an inter-process communication project from the 42 curriculum.

The objective is to transmit a string from a **client** process to a **server** process using only **two UNIX signals** (`SIGUSR1` and `SIGUSR2`), with no other IPC mechanisms allowed.

The program:
* Encodes each character into 8 bits and transmits them one by one via signals
* Reconstructs the original message on the server side in real time
* Detects and handles errors such as invalid PIDs or missing arguments
* Acknowledges every bit and every complete message for reliable delivery

For the bonus implementation, a **synchronous bit-level acknowledgment protocol** is used, ensuring zero signal loss and no race conditions — even under stress or with Unicode input.

-------------------------------------------------------------------------
## Communication Protocol

Transmission is built on a bitwise signal protocol:
* `SIGUSR1` represents binary `0`
* `SIGUSR2` represents binary `1`

Each character is sent as **8 bits** (most significant bit first). The server reconstructs characters by shifting and combining incoming bits until a full byte is received. A null terminator (`'\0'`) marks the end of the message.

The client waits for an acknowledgment signal from the server before sending the next bit, ensuring synchronization without `usleep` or arbitrary delays.

-------------------------------------------------------------------------
## Instructions

### Compilation

Clone the repository and run:

```bash
make
```

This will:
* Compile all source files
* Produce two executables:

```
./server
./client
```

To recompile from scratch:

```bash
make re
```

To clean object files:

```bash
make clean
```

To clean everything including the binaries:

```bash
make fclean
```

-------------------------------------------------------------------------

### Usage

> ⚠️ **The server and client must be run in separate terminals.**

#### Step 1 — Start the server (Terminal 1)

```bash
./server
```

Example output:

```
Server PID: 12345
```

The server will keep running and listening for incoming messages.

#### Step 2 — Send a message from the client (Terminal 2)

```bash
./client <PID> "<message>"
```

Replace `<PID>` with the PID printed by the server.

-------------------------------------------------------------------------

#### Examples

**ASCII string:**
```bash
./client 12345 "Hello, World!"
```

**Arabic (UTF-8):**
```bash
./client 12345 "مرحبا"
```

**Emojis (multi-byte UTF-8):**
```bash
./client 12345 "🔥🚀💀"
```

-------------------------------------------------------------------------

#### Expected behavior

* The server prints the received message immediately upon completion.
* After the full message is received, the client prints:

```
Message received by server
```

-------------------------------------------------------------------------

## Bonus Features

* **Message acknowledgment** — the server signals the client once the entire message has been received, confirming reliable delivery.
* **Bit-level acknowledgment** — each individual bit is acknowledged, preventing signal loss and eliminating race conditions entirely.
* **Unicode support (UTF-8)** — since the protocol transmits raw bytes, multi-byte characters (Arabic text, emojis, etc.) are handled correctly without special encoding logic.

-------------------------------------------------------------------------

## Technical Design

The program is built around a **synchronous signal-driven architecture**:
* Signal handling is implemented using `sigaction` for reliable delivery and access to sender metadata via `siginfo_t`.
* Synchronization is achieved using `sigprocmask` and `sigsuspend`, ensuring no signals are missed between sends.
* The server maintains a minimal internal state: the byte being reconstructed, the current bit index, and the active client PID.
* **Client switching safety** — if a new client connects mid-transmission, the server resets its state to avoid data corruption.
* **No arbitrary delays** — synchronization relies entirely on acknowledgments, not `usleep`.

-------------------------------------------------------------------------

## Resources

### UNIX Signals & IPC
* Signals — Linux man pages
* `sigaction` — Linux man pages
* `kill` — Linux man pages
* `sigprocmask` / `sigsuspend` — GNU C Library documentation

### Encoding & Binary
* ASCII Table
* UTF-8 Encoding — Wikipedia

-------------------------------------------------------------------------

### Use of AI in this project

AI assistance was used as a **learning and guidance tool**, specifically for:
* Debugging — identifying race conditions in signal handling and fixing synchronization issues
* Protocol design — refining the communication protocol to include reliable acknowledgments
* Optimization — replacing `pause()`-based waiting with `sigsuspend()` for signal-safe blocking
* Testing — generating edge-case and stress test scenarios to validate robustness
* Documentation — generating this README

All **final code, testing, debugging decisions, and validation** were reviewed and executed manually to ensure full understanding and compliance with 42 academic integrity expectations.

-------------------------------------------------------------------------

## Author

**42 student:** `moashraf`

Part of the **42 Abu Dhabi** curriculum.