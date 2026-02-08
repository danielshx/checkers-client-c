# Checkers Client in C

A multi-process checkers (Dame) game client written in C that communicates with a remote game server over TCP. Built as part of a systems programming course at LMU Munich.

## Highlights

- **Multi-process architecture** using `fork()` — a Thinker process computes moves while a Connector process handles all network I/O
- **Inter-process communication** via POSIX shared memory (`shmget`/`shmat`) and Unix pipes
- **Signal-driven coordination** using `SIGUSR1` and `SIGCHLD` between processes
- **TCP networking** with `getaddrinfo()` for protocol-agnostic server communication
- **Custom game protocol** — full implementation of the MNM Gameserver prolog and game phases
- **AI move calculation** with multi-jump detection and queen (king) piece logic
- **Zero memory leaks** — verified clean with Valgrind

## Architecture

```
┌─────────────────────────────────────────────┐
│                Game Server                  │
│              (TCP Socket)                   │
└──────────────────┬──────────────────────────┘
                   │
          TCP Connection
                   │
┌──────────────────┴──────────────────────────┐
│              Connector (Child)              │
│  • Handles server protocol (WAIT/MOVE/END)  │
│  • Reads board state into shared memory     │
│  • Sends SIGUSR1 to Thinker on MOVE         │
│  • Forwards computed moves to server        │
└──────┬───────────────────────┬──────────────┘
       │ Pipe (move string)    │ SIGUSR1 Signal
       │                       │
┌──────┴───────────────────────┴──────────────┐
│              Thinker (Parent)               │
│  • Reads board from shared memory           │
│  • Computes best move (jumps, queens)       │
│  • Writes move to pipe                      │
└─────────────────────────────────────────────┘
         ▲                          ▲
         └──── Shared Memory (SHM) ─┘
              Board, players, PIDs
```

## Build

```bash
make clean && make
```

Compiles with `gcc -Wall -Wextra -std=c99`. Produces `sysprak-client`.

## Usage

```bash
./sysprak-client -g <GAME-ID> -p <1|2> [-c <config-file>]
```

| Flag | Description |
|------|-------------|
| `-g` | 13-character alphanumeric game ID |
| `-p` | Player number (1 = white, 2 = black) |
| `-c` | Config file path (default: `client.conf`) |

### Example: Playing Against Yourself

```bash
# Terminal 1
./sysprak-client -g abc1234567890 -p 1

# Terminal 2
./sysprak-client -g abc1234567890 -p 2
```

## Configuration

`client.conf`:

```
Hostname = sysprak.priv.lab.nm.ifi.lmu.de
PortNumber = 1357
GameKindName = Checkers
```

## Project Structure

```
├── sysprak-client.c      Main entry, fork, signal handling, game loop
├── performConnection.c/h Prolog phase (VERSION, ID, PLAYER handshake)
├── spielverlauf.c/h      Game phase (WAIT, MOVE, GAMEOVER handling)
├── think.c/h             Move computation, board evaluation, queen logic
├── protocol.c/h          Low-level server communication, response parsing
├── shm.c/h               Shared memory setup and cleanup
├── config.c/h            Config file parser
├── output.c/h            Formatted console output
├── common.h              Shared data structures
├── Makefile              Build configuration
└── client.conf           Default server configuration
```

## Technical Details

- **Protocol**: Implements the full MNM Gameserver protocol — version negotiation, player registration, board synchronization, move submission
- **Shared Memory**: `IPC_PRIVATE` segments for parent/child data sharing with proper cleanup via `shmctl(IPC_RMID)`
- **Signal Handling**: `SIGUSR1` triggers move computation, `SIGCHLD` ensures clean shutdown after game over
- **Move Engine**: Supports regular moves, single/multi-jump captures, and queen (king) piece movement in all four diagonal directions
- **Robustness**: Atomic pipe writes to prevent race conditions, empty move guards, full error handling on all syscalls

## What I Learned

- Process creation and lifecycle management with `fork()`, `waitpid()`, `pause()`
- POSIX IPC mechanisms: shared memory, pipes, signals
- TCP socket programming with the BSD sockets API
- Debugging multi-process programs with Valgrind and GDB
- Race condition identification and prevention in concurrent systems

## License

MIT
