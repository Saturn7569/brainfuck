#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>

#define ARENA_IMPLEMENTATION
#include "thirdparty/arena.h"

// The size of the brainfuck array
#define BF_MEMSIZE 30000
// Set size for the loop_stack
// #define BF_LOOPSIZE 128

static char* load_file(Arena* ctx, const char* path) {
    // Set the max size of the program to 1024 for now
    size_t max_size = 1024;
    char* buf = arena_alloc(ctx, max_size);
    FILE* f = fopen(path, "r");

    if (fgets(buf, max_size, f) == NULL) {
	return NULL;
    }

    return buf;
}

static int exec_bf_until(char end, const char* program, size_t* ptr, uint8_t* mem, size_t offset) {
    size_t pos = 0;

    for (;;) {
#ifdef DEBUG
	printf("pos: %zu oper: %c ptr: %zu mem[ptr]: %d(%c)\n", pos + offset, program[pos + offset], *ptr, mem[*ptr], mem[*ptr]);
#endif
	switch (program[pos + offset]) {
	    case '+':
		mem[*ptr]++;
		break;
	    case '-':
		mem[*ptr]--;
		break;
	    case '>':
		if (*ptr == BF_MEMSIZE - 1) {
		    *ptr = 0;
		} else {
		    *ptr += 1;
		}
		break;
	    case '<':
		if (*ptr == 0) {
		    *ptr = BF_MEMSIZE - 1;
		} else {
		    *ptr -= 1;
		}
		break;
	    case '[':
		pos++;
		int loop_end;
		for (;;) {
		    loop_end = exec_bf_until(']', program, ptr, mem, pos + offset);
		    if (mem[*ptr] == 0) {
			break;
		    }
		}
		pos = loop_end - offset;
		break;
	    case '.':
		printf("%c", mem[*ptr]);
		break;
	    #ifdef BF_SPECIAL_CHARS
	    case ';':
		printf("%d ", mem[*ptr]);
		break;
	    #endif
	    default:
		break;
	}

	pos++;
	if (program[pos + offset] == end) {
	    return pos + offset;
	}
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
	fprintf(stderr, "Usage: %s <file>\n", argv[0]);
	return 1;
    }

    Arena arena = {0};

    const char* contents = load_file(&arena, argv[1]);
    // size_t contents_len = strlen(contents);

    uint8_t* mem = arena_alloc(&arena, BF_MEMSIZE);
    // size_t* loop_stack = arena_alloc(&arena, BF_LOOPSIZE);
    // size_t loop_stack_top = 0;
    size_t ptr = 0;

    exec_bf_until(0, contents, &ptr, mem, 0);

    arena_free(&arena);
    return 0;
}
