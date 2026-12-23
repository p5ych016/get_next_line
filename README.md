*This project has been created as part of the 42 curriculum by ayouikan.*

# get_next_line

A C function that reads a file descriptor **one line at a time**, no matter how large the file is or how small the read buffer is.

```c
char *get_next_line(int fd);
```

---

## Table of Contents

1. [Description](#description)
2. [Instructions](#instructions)
3. [Algorithm Explanation](#algorithm-explanation)
4. [Bonus Part](#bonus-part)
5. [Resources](#resources)
6. [AI Usage](#ai-usage)

---

## Description

### What is get_next_line?

`get_next_line` returns the next line available on a file descriptor each time it is called. Calling it in a loop reads an entire file (or any other readable descriptor, such as `stdin`) line by line until it returns `NULL`.

- The returned string **includes the trailing `\n`**, except when the last line of the input does not end with one.
- It returns `NULL` at end of file (EOF) or on error.
- The returned line is allocated with `malloc`; **the caller must `free` it**.

### Project goal

The goal is to learn how to read from a file descriptor in controlled chunks, and how to **keep state between function calls** without global variables. Concepts involved:

| Concept | Where it appears |
| --- | --- |
| File descriptors and `read()` | Reading `BUFFER_SIZE` bytes at a time from `fd` |
| `static` variables | `storge` keeps unread data alive between calls |
| Dynamic memory (`malloc` / `free`) | Buffers, joined strings, extracted lines |
| String manipulation | Custom `ft_strjoin`, `ft_substr`, `ft_strchr`, `ft_strlen` |
| Error and EOF handling | `read()` returning `-1` / `0`, allocation failures, invalid `fd` |

### Repository structure

```
.
├── get_next_line.c              # Mandatory: get_next_line + static helpers
├── get_next_line_utils.c        # Mandatory: string utilities
├── get_next_line.h              # Mandatory: prototypes and BUFFER_SIZE default
├── get_next_line_bonus.c        # Bonus: multiple file descriptors
├── get_next_line_utils_bonus.c  # Bonus: string utilities
├── get_next_line_bonus.h        # Bonus: prototypes and BUFFER_SIZE default
└── README.md
```

The repository contains no `Makefile` and no `main`; the function is meant to be compiled together with a test program (see [Instructions](#instructions)).

---

## Instructions

### Compilation

Mandatory part:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line.c get_next_line_utils.c main.c -o gnl
```

Bonus part:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

> Do not compile mandatory and bonus files together: both define `get_next_line` and the same utility functions, which would cause duplicate-symbol errors. A test program must also include the matching header (`get_next_line.h` or `get_next_line_bonus.h`).

### Defining `BUFFER_SIZE`

`BUFFER_SIZE` is the number of bytes requested from each `read()` call. It is set at compile time with the `-D` flag:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1     ...   # one byte per read()
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999  ...   # large chunks
```

If `-D BUFFER_SIZE=...` is omitted, the headers fall back to a default of **42**:

```c
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
```

If `BUFFER_SIZE <= 0`, `get_next_line` returns `NULL`.

### Example: reading a file

Create a `main.c` (not part of this repository):

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl some_file.txt
```

Reading from standard input works too, since it is just file descriptor `0`:

```sh
printf 'hello\nworld' | ./gnl /dev/stdin
```

### Automated test script

The script `test_get_next_line.sh` compiles and tests the function for you, so no `main.c` is needed.

From the project folder:

```sh
bash test_get_next_line.sh
```

Or give it the path to the project:

```sh
bash test_get_next_line.sh path/to/get_next_line
```

It tests the mandatory files, and the bonus files if they exist, with several `BUFFER_SIZE` values (the default, 1, 2, 41, 42, 43, 1000 and 10000000). AddressSanitizer is enabled when your compiler supports it. Each group prints its passed and failed counts, and failed cases are marked `KO`.

You can also test manually, as described below.

### Testing the mandatory part

Compile with several buffer sizes, with AddressSanitizer enabled to catch invalid accesses and leaks:

```sh
for bs in 1 3 42 100000; do
  cc -Wall -Wextra -Werror -g -fsanitize=address -D BUFFER_SIZE=$bs \
     get_next_line.c get_next_line_utils.c main.c -o gnl_$bs
  ./gnl_$bs some_file.txt
done
```

Inputs worth trying: a normal multi-line file, a file whose last line has no `\n`, an empty file, a file containing only newlines, a file with a very long single line, and `stdin`. Invalid descriptors (`-1`, or a closed `fd`) must return `NULL`.

For the implementation in this repository, these cases were run with `BUFFER_SIZE` set to 1, 3, 42 and 100000 under AddressSanitizer, with no errors reported.

### Testing the bonus part

Open two or more files and alternate calls between their descriptors. Each line must come from the correct file regardless of the order of calls:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line_bonus.h"

int main(void)
{
	int		fd1 = open("file1.txt", O_RDONLY);
	int		fd2 = open("file2.txt", O_RDONLY);
	char	*l1;
	char	*l2;

	while (1)
	{
		l1 = get_next_line(fd1);
		l2 = get_next_line(fd2);
		if (!l1 && !l2)
			break ;
		if (l1)
			printf("fd1: %s", l1);
		if (l2)
			printf("fd2: %s", l2);
		free(l1);
		free(l2);
	}
	return (0);
}
```

Compile it with the bonus files shown above.

---

## Algorithm Explanation

This section describes the logic implemented in `get_next_line.c`. (The bonus version is identical except for how the static storage is declared; see [Bonus Part](#bonus-part).)

### Overview

The function keeps a single `static char *storge` ("storage"): a heap string holding every byte that has been read from the file descriptor but **not yet returned** to the caller. Each call does three things:

1. **Fill**: read from `fd` and append to `storge` until it contains a `\n` or EOF is reached.
2. **Extract**: copy everything up to and including the first `\n` into a new string (the line).
3. **Trim**: replace `storge` with whatever follows that `\n`.

```
 get_next_line(fd)
        │
        ▼
 invalid fd / BUFFER_SIZE <= 0 ? ──yes──► return NULL
        │ no
        ▼
 storge == NULL ? ──yes──► storge = ft_strdup("")
        │
        ▼
 ft_read(): while storge has no '\n'
        │      read(fd, buffer, BUFFER_SIZE)
        │        ├─ < 0  → error     → free storge, return NULL
        │        ├─ == 0 → EOF       → stop reading
        │        └─ > 0  → storge = storge + buffer
        ▼
 storge is empty ("")?  ──yes──► free storge, return NULL   (nothing left: EOF)
        │ no
        ▼
 find_line()  → line = storge[0 .. first '\n']  (or to end of string)
 up_storge()  → storge = everything after that '\n' (NULL if nothing remains)
        │
        ▼
 return line
```

### Step by step

#### 1. Reading with `read()`

`ft_read(int fd, char **storge)` allocates a temporary `buffer` of `BUFFER_SIZE + 1` bytes. The extra byte is for the terminating `'\0'`, because `read()` does not null-terminate what it reads. Inside the loop:

```c
r_bytes = read(fd, buffer, BUFFER_SIZE);
...
buffer[r_bytes] = '\0';
tmp = ft_strjoin(*storge, buffer);
free(*storge);
*storge = tmp;
```

`read()` returns the number of bytes actually read, which may be less than `BUFFER_SIZE`. That count is used to terminate `buffer` correctly before appending it to the storage with `ft_strjoin`, which allocates a new string and leaves the old one to be freed.

#### 2. Effect of `BUFFER_SIZE`

`BUFFER_SIZE` only changes **how many `read()` calls** are needed, never the result:

| `BUFFER_SIZE` | Behaviour |
| --- | --- |
| Small (e.g. 1) | Many `read()` calls, one byte each. Slow, but returns the same lines. |
| Medium (e.g. 42) | A few reads per line for typical text. |
| Large (e.g. 100000) | One read may fetch many lines; the surplus stays in `storge` for the next calls. |

Because leftover data persists in `storge`, a single `read()` can serve several consecutive calls to `get_next_line`.

#### 3. The static variable

`storge` is declared `static` inside `get_next_line`, so it keeps its value between calls but is invisible outside the function (no global variable). On the very first call it is `NULL` and gets initialised to an empty string with `ft_strdup("")`, so `ft_strchr` and `ft_strjoin` never receive a `NULL` pointer.

#### 4. Searching for `\n`

Two places look for a newline:

- `ft_read` loops `while (!ft_strchr(*storge, '\n'))`. It stops reading as soon as the storage already contains a complete line. This also means that if the storage already holds a `\n` from a previous call, **no `read()` is performed at all**.
- `find_line` and `up_storge` scan manually with `while (storage[i] && storage[i] != '\n')` to locate the end of the line.

#### 5. Extracting the line (`find_line`)

`find_line` walks to the first `\n` (or the end of the string) and, if it stopped on a `\n`, moves one position further so the newline is included. It then returns `ft_substr(storge, 0, i)`, a freshly allocated copy of that part. If there is no `\n` (last line of a file without a trailing newline), the whole remaining storage is the line.

#### 6. Preserving the remainder (`up_storge`)

`up_storge` computes `start`, the index just after the newline, and builds the new storage with `ft_substr(storge, start, ft_strlen(storge + start))`. It then **frees the old storage**. If nothing remains after the line (or the allocation failed), it returns `NULL`, so the next call starts from scratch.

#### 7. Worked example

File content (no trailing newline): `hello\nworld`, with `BUFFER_SIZE = 4`.

| Call | Action | `storge` afterwards | Returned |
| --- | --- | --- | --- |
| 1 | `storge` is `NULL` → `""`. Read `"hell"`, no `\n`. Read `"o\nwo"` → storage `"hello\nwo"` contains `\n`, stop. Extract `"hello\n"`, keep `"wo"`. | `"wo"` | `"hello\n"` |
| 2 | `"wo"` has no `\n`. Read `"rld"` → `"world"`. Next `read()` returns `0` (EOF), stop. No `\n` found, so the line is `"world"`; nothing remains. | `NULL` | `"world"` |
| 3 | `storge` is `NULL` → `""`. `read()` returns `0`. Storage is still empty. | `NULL` | `NULL` (EOF) |

#### 8. EOF and error handling

| Situation | What happens |
| --- | --- |
| `fd < 0` or `BUFFER_SIZE <= 0` | Returns `NULL` immediately. |
| EOF (`read()` returns `0`) | `ft_read` stops looping. Any remaining text is returned as the last line. Once the storage is empty, the function frees it, resets it to `NULL` and returns `NULL`. |
| `read()` error (returns `-1`) | `ft_read` frees its buffer and returns `-1`; `get_next_line` frees `storge`, sets it to `NULL` and returns `NULL`. |
| `malloc` failure | Each allocation is checked (`ft_strdup`, `buffer`, `ft_strjoin`, `ft_substr`). On failure the function frees what it holds, resets `storge` to `NULL` and returns `NULL`. The one exception is `up_storge`: if it fails after the line was already extracted, the line is still returned and the remaining data is dropped (`storge` becomes `NULL`). |

#### 9. Memory management

- **`buffer`** (in `ft_read`): allocated once per call to `ft_read` and freed before it returns, on every path (success, EOF, `read` error, `ft_strjoin` error).
- **`storge`**: each `ft_strjoin` produces a new string, and the previous one is freed immediately. `up_storge` frees the old storage after copying the remainder. At EOF or on error it is freed and set to `NULL`.
- **`line`**: ownership passes to the caller, who must `free` it.
- If the caller **stops reading before EOF**, the remaining data stays allocated in the static variable until the program exits. Reading until `NULL` releases everything.

### Known limitations

- The strings are handled as C strings, so a **NUL byte (`'\0'`) inside the input** ends the data early for that chunk. The function is intended for text files.
- Every `ft_strjoin` copies the whole storage, so a single very long line read with a very small `BUFFER_SIZE` costs more time than one read with a larger buffer.

---

## Bonus Part

The bonus files (`get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`) allow `get_next_line` to be used on **several file descriptors at once**, switching between them freely without losing or mixing data.

### Why the mandatory version cannot do this

The mandatory version has a **single** `static char *storge`. If a second descriptor is read while the first still has unread data in the storage, that data is returned by mistake. For example, with `BUFFER_SIZE = 42`, reading one line from file A and then one line from file B returns the second line of A for B.

### How the bonus solves it

One storage pointer per descriptor, in a static array indexed by the descriptor number:

```c
static char	*storge[1024];
```

```
 storge[0]  → leftover data for fd 0
 storge[3]  → leftover data for fd 3
 storge[4]  → leftover data for fd 4
   ...
 storge[1023]
```

`get_next_line(fd)` now works on `storge[fd]` only. All other logic (`ft_read`, `find_line`, `up_storge`) is unchanged, since those helpers receive the specific storage string to work on. Each descriptor has its own independent state, and freeing it at EOF or on error affects only that descriptor.

### Differences between mandatory and bonus

| | Mandatory | Bonus |
| --- | --- | --- |
| Static storage | `static char *storge;` | `static char *storge[1024];` |
| Descriptors handled | One at a time | Several, interleaved freely |
| Guard condition | `fd < 0 \|\| BUFFER_SIZE <= 0` | `fd < 0 \|\| BUFFER_SIZE <= 0 \|\| fd >= 1024` |
| Included header | `get_next_line.h` | `get_next_line_bonus.h` |
| Utility functions | Same | Same (only the included header differs) |

The bonus supports descriptors from `0` to `1023`; any `fd >= 1024` returns `NULL`. This limit is a fixed constant in the code.

---
