# Byte Ring Buffer (C11)

![C CI](https://github.com/TWOJ_NICK/c-essentials/actions/workflows/ci.yml/badge.svg)

Lightweight, caller-allocated byte ring buffer designed for embedded systems, modeled after the Linux kernel `kfifo` design.

## Key Design Choices

- **Zero dynamic allocation:** Caller provides the backing `uint8_t` array — deterministic memory usage, no `malloc`/`free`.
- **Full capacity utilization (`kfifo` pattern):** Free-running `size_t` `head` and `tail` counters allow using all `N` slots without wasting a sentinel byte.
- **Bitwise indexing:** Enforces power-of-two capacity (`(cap & (cap - 1)) == 0`) so physical index calculation uses `& (cap - 1)` instead of slow modulo division (`%`).
- **Wraparound-safe arithmetic:** Unsigned subtraction (`head - tail`) remains exact even when `head` overflows `SIZE_MAX`.
- **Block transfers:** `rb_write` and `rb_read` transfer contiguous chunks via up to two `memcpy` calls when wrapping around the end of the backing array.
- **Concurrency note:** Designed for single-context use out of the box. Sharing across an ISR and main loop requires external synchronization (e.g. IRQ masking or atomic load/store barriers).

## API Overview

| Function | Description |
| :--- | :--- |
| `rb_init` / `rb_reset` | Initialize with caller-owned buffer (power-of-two size) / clear indices |
| `rb_push` / `rb_pop` / `rb_peek` | Single-byte push, pop, and non-destructive read |
| `rb_write` / `rb_read` | Block write/read returning actual number of bytes transferred |
| `rb_count` / `rb_free_slots` | Current number of stored bytes / remaining free capacity |
| `rb_is_empty` / `rb_is_full` | Buffer state checks |

## Usage Example

```c
#include "ring_buffer.h"

uint8_t storage[64];
ring_buffer_t rb;

rb_init(&rb, storage, sizeof(storage));

/* Single-byte operations */
uint8_t byte = 0;
rb_push(&rb, 0xAB);
rb_pop(&rb, &byte);

/* Block operations */
const uint8_t tx[] = {0x01, 0x02, 0x03, 0x04};
uint8_t rx[4] = {0};

size_t written = rb_write(&rb, tx, sizeof(tx));
size_t read    = rb_read(&rb, rx, sizeof(rx));
```

## Build & Tests

Unit tests cover initialization, wraparound, `SIZE_MAX` index overflow, block transfers, and `NULL`/edge-case handling, compiled with strict C11 warnings (`-Wall -Wextra -Werror -Wpedantic -Wconversion`) and Address/UndefinedBehavior Sanitizers (`ASan` + `UBSan`).

```bash
make test
make clean
```

Automatically verified on every push via GitHub Actions CI.
