# C Preprocessor - mypreprocessor

## About the Project

A simple C preprocessor developed using C programming and modular programming concepts.

The program accepts a C source file through command-line arguments, processes it and generates an output file with the `.i` extension.

## Features

- **Comment Removal:** Removes single-line (`//`) and multi-line (`/* */`) comments.
- **File Inclusion:** Includes the contents of local header files.
- **Macro Substitution:** Supports object-like macros and simple function-like macros.
- **Command-Line Arguments:** Accepts the input filename through command-line arguments.
- **Modular Programming:** Uses separate C source and header files.

## Project Structure

```text
mypreprocessor/
├── main.c
├── comment_removal.c
├── comment_removal.h
├── file_inclusion.c
├── file_inclusion.h
├── macro_handler.c
├── macro_handler.h
├── Makefile
├── input.c
└── header.h
```

## Compilation

Compile using GCC:

```bash
gcc main.c comment_removal.c file_inclusion.c macro_handler.c -o mypreprocessor
```

## Execution

```bash
./mypreprocessor input.c
```

The program generates:

```text
input.i
```

## Technologies Used

- C Programming
- GCC Compiler
- Linux / Ubuntu
- Git and GitHub

## Note

This is an educational implementation supporting basic preprocessing operations. It is not a complete implementation of the standard C preprocessor.
