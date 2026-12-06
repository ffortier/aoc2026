#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

enum opcode {
    OPCODE_A,
    OPCODE_MUL,
    OPCODE_DIV,
    OPCODE_REPLACE,
    OPCODE_OCTAL,
    OPCODE_BACKSPACE,
};

struct instruction {
    enum opcode opcode;
    int a;
    int b;
};

struct solution {
    int value;
    int depth;
};

struct solutions {
    struct solution* items;
    size_t length;
    size_t capacity;
};

struct instructions {
    struct instruction* items;
    size_t length;
};

void generate(
        const struct instructions*,
        struct solutions*,
        int state,
        int depth,
        int max_depth);

int main() {
    struct instruction items[] = {
        (struct instruction) {
            .opcode = OPCODE_MUL,
            .a = 9,
        },
        (struct instruction) {
            .opcode = OPCODE_BACKSPACE,
        },
        (struct instruction) {
            .opcode = OPCODE_REPLACE,
            .a = 1,
            .b = 9,
        },
        (struct instruction) {
            .opcode = OPCODE_A,
            .a = 9,
        },
        (struct instruction) {
            .opcode = OPCODE_REPLACE,
            .a = 0,
            .b = 6,
        },
        (struct instruction) {
            .opcode = OPCODE_MUL,
            .a = 8,
        },
        (struct instruction) {
            .opcode = OPCODE_A,
            .a = 2,
        },
        (struct instruction) {
            .opcode = OPCODE_DIV,
            .a = 3,
        },
        (struct instruction) {
            .opcode = OPCODE_OCTAL,
        },
    };

    struct solutions solutions = {0};
    solutions.items = malloc(sizeof(*solutions.items) * 10000);
    solutions.capacity = 10000;

    struct instructions instructions = {
        .items = &items[0],
        .length = sizeof(items) / sizeof(items[0]),
    };

    generate(&instructions, &solutions, 0, 0, -1);

    printf("solutions %zu\n", solutions.length);

    int sum = 0;

    for (size_t i = 0; i < solutions.length; i++) {
  //      printf("%d\t%d\n", solutions.items[i].value, sum);
        sum += solutions.items[i].value;
    }

    printf("sum %d\n", sum);
}

struct solution* find_solution(
        const struct solutions* solutions,
        int value) {
    for (size_t i = 0; i < solutions->length; i++) {
        if (solutions->items[i].value == value) {
            return &solutions->items[i];
        }
    }

    return NULL;
}

int replace(int state, int a, int b) {
    char buf[10] = {0};
    snprintf(buf, 10, "%d", state);
    
    for (int i = 0; buf[i] != 0; i++) {
        if (buf[i] == a + '0') {
            buf[i] = b + '0';
        }
    }
    return atoi(buf);
}

int octal(int state) {
    char buf[10] = {0};
    snprintf(buf, 10, "%o", state);
    int new_state = atoi(buf);
    return new_state;
}

void generate(
        const struct instructions* instructions,
        struct solutions* solutions,
        int state,
        int depth,
        int max_depth) {
    if (state >= 10000) return;
//printf("depth %d\n", depth);
    struct solution* prev = find_solution(solutions, state);

    if (prev != NULL) {
        if (prev->depth <= depth) {
            return;
        }
        prev->depth = depth;
    } else {
        assert(solutions->length < solutions->capacity);
        solutions->items[solutions->length++] = (struct solution) {
            .value = state,
            .depth = depth,
        };
    }

    if (max_depth >= 0 && depth >= max_depth) {
        return;
    }

    for (size_t i = 0; i < instructions->length; i++) {
        struct instruction* instruction = &instructions->items[i];

        int new_state;
        switch (instruction->opcode) {
            case OPCODE_A:
                new_state = state * 10 + instruction->a;
                break;
            case OPCODE_MUL:
                new_state = state * instruction->a;
                break;
            case OPCODE_DIV:
                new_state = state / instruction->a;
                break;
            case OPCODE_REPLACE:
                new_state = replace(state, instruction->a, instruction->b);
                break;
            case OPCODE_OCTAL:
                new_state = octal(state);
                break;
            case OPCODE_BACKSPACE:
                new_state = state / 10;
                break;
            default:
                assert(false);
        }
        generate(instructions, solutions, new_state, depth + 1, max_depth);
    }
}


