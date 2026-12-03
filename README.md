# circbuf

`circbuf` is a small fixed-size circular buffer for embedded systems. It stores fixed-size elements in a caller-provided buffer and never allocates memory. When the buffer is full, a new element overwrites the oldest one.

## Files

| File | Description |
| ------ | ------------- |
| `circbuf.h` | Public API, types and return codes |
| `circbuf.c` | Implementation |

## Features

- No dynamic memory allocation; the caller owns the storage.
- Fixed-size elements, copied by value with `memcpy`.
- Overwrite-oldest policy when full: `circbuf_put` succeeds for any valid argument.
- Full capacity is usable: `buffer_size` elements can be stored.
- NULL checks on every public function.
- Initialization rejects zero sizes and sizes whose product `buffer_size * element_size` would overflow `UINT32_MAX`.

## Requirements

- C99 or later.
- Standard headers: `<stdint.h>`, `<stdbool.h>`, `<string.h>`.

## Integration

Add `circbuf.c` to your build and include `circbuf.h`:

```c
#include "circbuf.h"
```

## API

### Types

```c
struct circbuf_t {
  uint32_t tail_index;
  uint32_t head_index;
  uint32_t fill_size;
  uint32_t buffer_size;
  uint32_t element_size;
  void *buffer;
};
```

Treat the fields as private. Use the functions below to access the buffer.

### Return codes

| Macro | Value | Meaning |
| ------- | ------- | ---------- |
| `RET_CIRCBUF_OK` | `0x01u` | Equivalent to `true`, kept so code comparing with it still works |
| `RET_CIRCBUF_NG` | `0x00u` | Equivalent to `false`, kept so code comparing with it still works |

`circbuf_put` and `circbuf_get` return `bool`. Use `true` and `false` in new code.

### Functions

| Function | Description |
| ---------- | ------------- |
| `void circbuf_init(circbuf_t *circbuf, void *buffer, uint32_t buffer_size, uint32_t element_size)` | Reset the buffer and zero `buffer_size * element_size` bytes of `buffer`. If `circbuf` is NULL, nothing happens. If `buffer` is NULL, `buffer_size` or `element_size` is 0, or the product overflows `uint32_t`, the buffer is left uninitialized. |
| `bool circbuf_isinit(circbuf_t *circbuf)` | Returns `true` if the buffer is initialized. Returns `false` for NULL. |
| `uint32_t circbuf_available(struct circbuf_t *circbuf)` | Returns the number of free slots, or 0 if the buffer is not initialized. |
| `bool circbuf_is_empty(circbuf_t *circbuf)` | Returns `true` if no elements are stored. Returns `true` for NULL. |
| `bool circbuf_is_full(circbuf_t *circbuf)` | Returns `true` if `buffer_size` elements are stored. Returns `false` if the buffer is not initialized. |
| `bool circbuf_put(circbuf_t *circbuf, void *data)` | Copy one element from `data` to the tail. If the buffer is full, the oldest element is discarded. Returns `true`, or `false` if the buffer is not initialized or `data` is NULL. |
| `bool circbuf_get(circbuf_t *circbuf, void *data)` | Copy the oldest element into `data` and remove it. Returns `true`, or `false` if the buffer is not initialized, empty, or `data` is NULL. |
| `uint32_t circbuf_get_count(circbuf_t *circbuf)` | Returns the number of stored elements, or 0 if the buffer is not initialized. |

## Usage

```c
#include "circbuf.h"

#define LOG_SLOTS 8U

typedef struct {
  uint16_t id;
  uint16_t value;
} sample_t;

static sample_t storage[LOG_SLOTS];
static circbuf_t samples;

void app_init(void)
{
  circbuf_init(&samples, storage, LOG_SLOTS, sizeof(sample_t));
}

void sampler_isr(uint16_t id, uint16_t value)
{
  sample_t s = { .id = id, .value = value };

  circbuf_put(&samples, &s);
}

void consumer(void)
{
  sample_t s;

  while (circbuf_get(&samples, &s)) {
    /* process s */
  }
}
```

The example above shares one buffer between an ISR and a task. It is not safe as written; see Thread safety.

## Behavior notes

- `circbuf_put` on a full buffer discards the oldest element and returns `RET_CIRCBUF_OK`. The caller cannot tell that an element was lost. To detect loss, check `circbuf_is_full` before `circbuf_put`.
- `circbuf_put` and `circbuf_get` copy `element_size` bytes. `data` must point to at least `element_size` readable (put) or writable (get) bytes.
- `circbuf_get` does not clear the slot it removes.
- Re-calling `circbuf_init` on an existing buffer discards its contents.

## Thread safety

`circbuf` does not use locks, critical sections or atomic operations. `circbuf_put` and `circbuf_get` update `tail_index`, `head_index` and `fill_size` in separate steps, so an interrupt during a call can corrupt the state.

- Do not share one buffer between an ISR and a task, or between two tasks, without external protection.
- For single-producer / single-consumer use across an interrupt, wrap each `circbuf_put` and `circbuf_get` call in a critical section.

## Known issues

1. **Not safe for concurrent use.** See Thread safety above.
2. **Overwrite is silent.** `circbuf_put` returns `RET_CIRCBUF_OK` even when it discards the oldest element.
