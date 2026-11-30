*This project has been created as part of the 42 curriculum by wkadiri.*

# Description

Get Next Line is a project that aims to introduce us to the Linux file system and how to interact with it using basic system calls such as `open()` and `read()`.

The objective is to extract one line from an open file each time the `get_next_line()` function is called.

The bonus part allows the function to handle multiple files at the same time.

# Instructions

To compile the project, use the following command:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

The `-D` flag defines a macro during compilation. In this project, it is used to define `BUFFER_SIZE`, which determines the number of bytes read in each call to `read()`.

You can change the value of `BUFFER_SIZE` depending on your tests.

# Resources

- Linux manual pages: `open()` and `read()`.
- Linux Virtual File System (VFS) documentation.

AI was used to search for relevant resources and documentation related to the project.

# Algorithm

I used a static variable to preserve data between successive calls to `get_next_line()`. This allows the function to keep unread data even after it returns a line.

The algorithm is divided into the following steps:

1. **Read:** Read data from the file and store it in the stash until a newline is found or the end of the file is reached.
2. **Get line length:** Determine the length of the next line in the stash.
3. **Extract line:** Allocate memory and extract the line to return.
4. **Update stash:** Remove the extracted line from the stash and keep the remaining data for the next call.

This approach avoids losing unread data between function calls.