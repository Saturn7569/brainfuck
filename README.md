# Brainfuck

A simple Brainfuck interpreter.

## Compilation

This is a single file of c99 so compilation is very simple.

You can define `BF_SPECIAL_CHARS` for some extra debug operators like `;` or `DEBUG` to print every cycle for debugging.

*note: to define a macro at compile time you use the -D flag (for example `gcc main.c -DDEBUG`)*

## License

This "project" is licensed under the [WTFPL](LICENSE.txt).
