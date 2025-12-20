This project has been created as part of the 42 curriculum by <tecker>.

# Description
This project is a custom implementation of the standard C `printf`. The goal is to learn how formatted output works in C and practice using variadic functions, pointers, and string manipulation. The program handles characters, strings, pointers, and numeric types including integers, unsigned integers and hexadecimal conversion. Supported flags include `0`, `.`, `#`, `+`, `-`, and space.

# Instructions
1. Clone the repository.
2. Compile the project using the provided Makefile:  
   ```bash
	make
	````

3. To compile the bonus part:

   ```bash
   make bonus
   ```
4. Compile a C file with the library:

   ```bash
   cc -Wall -Werror -Wextra test.c libftprintf.a
   ```

# Resources

* [variable argument lists tutorial (YouTube)](https://www.youtube.com/watch?v=oDC208zvsdg&t=560s)
* [printf manual 1](https://cplusplus.com/reference/cstdio/printf/)
* [printf manual 2](https://man7.org/linux/man-pages/man3/printf.3.html)

AI was used to help making the Makefile to compile both mandatory and bonus part into a single lib without relinking

# Algorithm and Data Structure

The project uses a variadic function to read arguments and a function pointer to select the appropriate prep function. A single structure stores flags and other information. Strings are built dynamically. Padding and width are buffered before printing to reduce system calls.
