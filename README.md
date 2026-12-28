*This project has been created as part of the 42 curriculum by rtouirta.*
 
# get_next_line
 
## Description
 
`get_next_line` is a C function that returns one line at a time from a file descriptor. Calling it repeatedly reads a file (or standard input) line by line, until nothing is left.
 
```c
char *get_next_line(int fd);
```
 
- It returns the line that was read, **including the trailing `\n`**, except for the last line of a file that doesn't end with a newline.
- It returns `NULL` when there is nothing left to read, or when an error occurs.
- It works with any `BUFFER_SIZE` (1, 9999, 10000000, ...), set at compile time.
- It must not read the whole file up front: it reads only as much as it needs to complete the current line.
 
The goal of the project is to learn about **static variables**, **file descriptors** and the `read` system call, and about careful **heap memory management** (every allocation freed, no leaks, no crashes).
 
Allowed external functions: `read`, `malloc`, `free`.
 
### Files
 
| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` and the `reading` helper |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr` |
| `get_next_line.h` | prototypes, includes, default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | bonus: multiple file descriptors |
| `get_next_line_utils_bonus.c` | bonus helpers |
| `get_next_line_bonus.h` | bonus header |
 
## Instructions
 
### Compilation
 
The function is compiled together with your own `main`. The buffer size is chosen with `-D BUFFER_SIZE=n`:
 
```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```
 
If `-D BUFFER_SIZE` is not given, the header defines a default of `42`, so this also compiles:
 
```sh
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```
 
Bonus (several file descriptors at once):
 
```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```
 
### Usage
 
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
 
int	main(void)
{
	int		fd;
	char	*line;
 
	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```
 
The caller owns every returned line and must `free` it. The function also works on standard input: `get_next_line(0)`.
 
### Testing
 
The implementation was tested with `BUFFER_SIZE` 1, 3, 42, 9999 and 10000000 on:
 
- a normal multi-line file
- an empty file
- a file made only of newlines
- a file with no trailing newline
- a file ending with a newline
- a single line of 100,000 characters
- invalid file descriptors (`-1`, a closed or never-opened fd) and a directory used as an fd
- standard input
 
The output was identical for every buffer size, and AddressSanitizer reported no memory errors or leaks. The bonus was tested by alternating `get_next_line` calls between two open files.
 
## Algorithm
 
### The problem
 
`read` gives raw bytes in chunks of at most `BUFFER_SIZE`, with no idea of what a line is. A chunk can end in the middle of a line, or contain several lines, or the end of one line and the start of the next. The kernel remembers how far we have read in the file (the offset), and never gives the same bytes twice. So any bytes we read **past the end of the line we return** would be lost unless we keep them somewhere that survives between calls.
 
### The solution: a static stash
 
The function keeps one `static char *res` (the "stash"): text that was already read from the file but not yet returned. A static variable keeps its value between calls, and it is not a global variable, which the subject forbids.
 
Each call does three steps.
 
**1. Fill the stash (`reading`).** While the stash contains no `\n` and `read` has not reached the end of the file:
 
1. `read` up to `BUFFER_SIZE` bytes into a temporary buffer of `BUFFER_SIZE + 1` bytes.
2. Put a `'\0'` right after the bytes that were read (`read` does not add one).
3. Join the buffer onto the stash into a new string, free the old stash, and point the stash to the new string.
 
The loop condition is checked **before** each `read`, so if the stash already holds a full line from the previous call, no `read` happens at all. If `read` returns `-1`, the buffer and the stash are freed and `NULL` is returned.
 
**2. Extract the line.** Find the first `\n` in the stash (or the end of the string if there is none). Copy everything up to and including it into a new string: that is the line to return.
 
**3. Keep the rest.** Copy everything after the `\n` into a new string, free the old stash, and make that the new stash for the next call.
 
If after step 1 the stash is empty, there is nothing left (end of file, or an empty file), so the stash is freed, set to `NULL`, and `NULL` is returned.
 
### Example
 
File `hello\nworld\n`, `BUFFER_SIZE` 3:
 
| Call | Reads | Stash after reading | Returned | Stash after |
|---|---|---|---|---|
| 1 | `hel`, `lo\n` | `hello\n` | `hello\n` | `NULL` |
| 2 | `wor`, `ld\n` | `world\n` | `world\n` | ``NULL` |
| 3 | `read` returns 0 | `(empty)` | `NULL` | `NULL` |
 
With `BUFFER_SIZE` 20, the first call reads the whole file at once, returns `hello\n`, and keeps `world\n` in the stash. The second call finds a `\n` already in the stash and returns `world\n` without calling `read`.
 
### Why this design
 
- **Reads as little as possible.** The loop stops as soon as the stash has a `\n`. The file is never read entirely before processing.
- **Correct for any `BUFFER_SIZE`.** Small buffers just need more loop iterations. Large buffers leave more text in the stash for later calls. The buffer is allocated on the heap, so even a very large `BUFFER_SIZE` does not overflow the stack.
- **Simple memory rules.** Every join and every cut makes a new string and frees the old one, so there is exactly one owner of each allocation at any time. The temporary buffer is freed before `reading` returns, on every path.
- **Robust at the edges.** An empty file, a last line without `\n`, a read error and an invalid fd all return `NULL` (or the unterminated last line) without crashing or leaking.
- **Cost.** Joining creates a new string each time, so a very long line with a tiny `BUFFER_SIZE` does a lot of copying (quadratic in the line length). This is accepted for simplicity.
 
### Bonus: several file descriptors
 
The bonus replaces the single stash with `static char *res[FD_SETSIZE]`, a single static array with one stash per file descriptor, indexed by the fd. The fd is the slot number, like in the kernel's fd table. This way reading fd 3, then fd 4, then fd 3 again does not mix their leftover text. `FD_SETSIZE` is 1024, the usual per-process limit on open fds, and any `fd` outside `0 <= fd < FD_SETSIZE` returns `NULL` before the array is touched. The helper `reading` is unchanged: it receives one stash (`res[fd]`) and does not know about the array.
 
## Resources
 
### References
 
- Linux manual pages
- The 42 subject for `get_next_line` 
- youtube
- random site webs
 
### Use of AI
 
AI was used as a **tutor**, not to produce the project:
 
- **Concepts:** explaining static variables, stack vs heap, file descriptors and the kernel tables behind them (fd table, open file table, inodes), what `read` returns and how the offset works, `BUFFER_SIZE` and `-D`, signed `char` and why the bonus needs an array of stashes.
- **Review:** pointing out bugs in my own code as I wrote it (leaks on read error, `NULL` first call,I made the fixes myself.

 
The functions in `get_next_line.c`, `get_next_line_utils.c` and the bonus files were written and debugged by me, and I can explain each line.
 