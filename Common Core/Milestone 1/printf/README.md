*This project has been created as part of the 42 curriculum by aldel-lu*

**Description**

The aim of this project is to recreate a manual reimplementation of the printf function. It
supports the following format identifiers:
- %c Prints a single character.
- %s Prints a string (as defined by the common C convention).
- %p The void * pointer argument has to be printed in hexadecimal format.
- %d Prints a decimal (base 10) number.
- %i Prints an integer in base 10.
- %u Prints an unsigned decimal (base 10) number.
- %x Prints a number in hexadecimal (base 16) lowercase format.
- %X Prints a number in hexadecimal (base 16) uppercase format.
- %% Prints a percent sign.

The files present in the repository include the header file (ft_printf.h), which defines the
necessary functions included in the other .c file, as well as the Makefile to compile.

**Instructions**

1. Compile with "make" to obtain the archive "libftprintf.a";
2. (optional) use the command "clean" to remove the .o files;
3. You can now use the ft_printf function by compiling whatever function with the designated main by adding the aforementioned archive.

**Resources**

- geeksforgeeks.org : Research on variadic functions and their implementation.
- As well as the friends made along the way (in 42).
- No AI was used.
