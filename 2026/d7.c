#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct str {
    const char* items;
    size_t length;
} str_t;

typedef enum opcode {
    OPCODE_ABS,
    OPCODE_REL,
    OPCODE_BTW,
} opcode_t;

typedef struct instruction {
    opcode_t opcode;
    str_t name; 
    str_t body;
    union {
        struct {
            int lng;
            int lat;
        } absolute;
        struct {
            int lng;
            int lat;
            str_t ref;
        } relative;
        struct {
            str_t a;
            str_t b;
        } between;
    } as;
} instruction_t;

typedef struct instructions {
    instruction_t* items;
    size_t length;
    size_t capacity;
} instructions_t;

typedef struct parser {
    const char* input;
    size_t offset;
    size_t line;
} parser_t;

static bool streq(str_t lhs, str_t rhs) {
    if (lhs.length != rhs.length) return false;

    return strncmp(lhs.items, rhs.items, lhs.length) == 0;
}

static char* read_file(const char* path) {
    char *buf;

    FILE* input = fopen(path, "r");

    if (!input) {
        perror("fopen failed");
        return NULL;
    }

    fseek(input, 0, SEEK_END);
    size_t input_size = ftell(input);
    fseek(input, 0, SEEK_SET);
    buf = calloc(input_size + 1, sizeof(*buf));

    size_t offset = 0;
    ssize_t cb;

    while (true) {
        cb = fread(buf + offset, sizeof(*buf), input_size - offset, input);

        switch (cb) {
            case -1:
                perror("fread failes");
                goto err;
            case 0:
                goto done;
            default:
                offset += cb;
                break;
        }
    }

err:
    free(buf);
    buf = NULL;

done:
    fclose(input);

    return buf;
}

static str_t read_ident(parser_t* parser) {
    size_t start_offset = parser->offset;

    while (!isspace(parser->input[parser->offset])) {
        parser->offset++;
    }

    return (str_t) {
        .items = &parser->input[start_offset],
        .length = parser->offset++ - start_offset,
    };
}

static bool try_read_literal(parser_t* parser, const char* literal) {
    size_t length = strlen(literal);

    if (strncmp(&parser->input[parser->offset], literal, length) != 0) return false;

    assert(isspace(parser->input[parser->offset + length]));

    parser->offset += length + 1;

    return true;
}

static void read_literal(parser_t* parser, const char* literal) {
    bool res = try_read_literal(parser, literal);

    assert(res);
}

static void read_coordinates(parser_t* parser, int* lng, int* lat) {
    *lng = 0;
    *lat = 0;

    bool negative = false;

    if (parser->input[parser->offset] == '-') {
        negative = true;
        parser->offset++;
    }

    if (parser->input[parser->offset] == '+') {
        parser->offset++;
    }

    while (isdigit(parser->input[parser->offset])) {
        *lng *= 10;
        *lng += parser->input[parser->offset++] - '0';
    }

    if (negative) *lng *= -1;


    assert(parser->input[parser->offset] == ',');

    parser->offset++;
    
    negative = false;

    if (parser->input[parser->offset] == '-') {
        negative = true;
        parser->offset++;
    }
    if (parser->input[parser->offset] == '+') {
        parser->offset++;
    }

    while (isdigit(parser->input[parser->offset])) {
        *lat *= 10;
        *lat += parser->input[parser->offset++] - '0';
    }

    if (negative) *lat *= -1;

    assert(isspace(parser->input[parser->offset]));

    parser->offset++;
}

static bool parse_next(parser_t* parser, instruction_t* instruction) {
    if (parser->input[parser->offset] == 0) {
        return false;
    }

    instruction->name = read_ident(parser);
    size_t body_offset = parser->offset;

    if (try_read_literal(parser, "is between")) {
        instruction->opcode = OPCODE_BTW;
        instruction->as.between.a = read_ident(parser);
        read_literal(parser, "and");
        instruction->as.between.b = read_ident(parser);
    } else if (try_read_literal(parser, "is at")) {
        instruction->opcode = OPCODE_ABS;
        read_coordinates(parser, &instruction->as.absolute.lng, &instruction->as.absolute.lat); 
    } else if (try_read_literal(parser, "is")) {
        instruction->opcode = OPCODE_REL;
        read_coordinates(parser, &instruction->as.relative.lng, &instruction->as.relative.lat);
        read_literal(parser, "from");
        instruction->as.relative.ref = read_ident(parser);
    } else {
        printf("error parsing instructions at line %zu", parser->line + 1);
        assert(false);
    }

    instruction->body = (str_t) {
        .items = &parser->input[body_offset],
        .length = parser->offset - body_offset - 1,
    };

    parser->line += 1;

    return true;
}

static bool check_seen(const str_t* seen, size_t seen_length, str_t needle) {
    for (size_t i = 0; i < seen_length; i++) {
        if (streq(seen[i], needle)) {
            return true;
        }
    }
    return false;
}

static instruction_t* find_alias(instructions_t* instructions, str_t body) {
    printf("searching %.*s\n", body.length, body.items);
    for (size_t i = 0; i < instructions->length; i++) {
        if (streq(instructions->items[i].body, body)) {
            return &instructions->items[i];
        }
    }

    return NULL;
}

static instruction_t* find_instruction(instructions_t* instructions, str_t ref) {
    for (size_t i = 0; i < instructions->length; i++) {
        if (streq(instructions->items[i].name, ref)) {
            return &instructions->items[i];
        }
    }

    return NULL;
}

static int middle(int a, int b) {
    return (a + b) / 2;
}

int main(int argc, char** argv) {
    char* program = argv[0];

    if (argc < 2) {
        fprintf(stderr, "missing arg: %s <input>", program);
        return 1;
    }

    char* buf = read_file(argv[1]);

    if (buf == NULL) {
        return 1;
    }

    parser_t parser = {
        .input = buf,
        .offset = 0,
        .line = 0,
    };

    instructions_t instructions = {
        .items = malloc(sizeof(instruction_t) * 1000),
        .length = 0,
        .capacity = 1000
    };

    instruction_t instruction;

    while (parse_next(&parser, &instruction)) {
        assert(instructions.length < instructions.capacity);
        instructions.items[instructions.length++] = instruction;
    }

    printf("read %zu instructions\n", instructions.length);

    instructions_t sorted = {
        .items = malloc(sizeof(instruction_t) * instructions.length),
        .capacity = instructions.length,
        .length = 0,
    };

    str_t* seen = malloc(sizeof(*seen) * instructions.length);
    size_t seen_length = 0;
    size_t max = instructions.length;

    while (instructions.length && max--) {
        for (size_t i = 0; i < instructions.length; i++) {
            switch (instructions.items[i].opcode) {
                case OPCODE_ABS:
                    {
                        assert(sorted.length < sorted.capacity);
                        sorted.items[sorted.length++] = instructions.items[i];
                        seen[seen_length++] = instructions.items[i].name;
                        instructions.items[i--] = instructions.items[--instructions.length];
                    }
                    break;
                case OPCODE_REL:
                    if (check_seen(seen, seen_length, instructions.items[i].as.relative.ref)) {
                        assert(sorted.length < sorted.capacity);
                        sorted.items[sorted.length++] = instructions.items[i];
                        seen[seen_length++] = instructions.items[i].name;
                        instructions.items[i--] = instructions.items[--instructions.length];
                    }
                    break;
                case OPCODE_BTW:
                    if (check_seen(seen, seen_length, instructions.items[i].as.between.a) && check_seen(seen, seen_length, instructions.items[i].as.between.b)) {
                        assert(sorted.length < sorted.capacity);
                        sorted.items[sorted.length++] = instructions.items[i];
                        seen[seen_length++] = instructions.items[i].name;
                        instructions.items[i--] = instructions.items[--instructions.length];
                    }
                    break;
            }
        }
    }

    for (size_t i = 0; i < instructions.length; i++) {
        instruction_t* alias = find_alias(&sorted, instructions.items[i].body);

        if (alias == NULL) continue;
        assert(sorted.length < sorted.capacity);

        instructions.items[i].opcode = OPCODE_REL;
        instructions.items[i].as.relative.ref = alias->name;
        instructions.items[i].as.relative.lng = 0;
        instructions.items[i].as.relative.lat = 0;
printf("alias %.*s -> %.*s\n", instructions.items[i].name.length, instructions.items[i].name.items, alias->name.length, alias->name.items);
        sorted.items[sorted.length++] = instructions.items[i];
    }

    for (size_t i = 0; i < sorted.length; i++) {
        switch (sorted.items[i].opcode) {
            case OPCODE_REL:
                //printf("%.*s relative from %.*s\n",
                //        sorted.items[i].name.length, sorted.items[i].name.items,
                //        sorted.items[i].as.relative.ref.length, sorted.items[i].as.relative.ref.items);
                {
                    instruction_t* dep = find_instruction(&sorted, sorted.items[i].as.relative.ref);
                    assert(dep != NULL);
                    assert(dep->opcode == OPCODE_ABS);
                    sorted.items[i].opcode = OPCODE_ABS;
                    sorted.items[i].as.absolute.lng = dep->as.absolute.lng + sorted.items[i].as.relative.lng;
                    sorted.items[i].as.absolute.lat = dep->as.absolute.lat + sorted.items[i].as.relative.lat;
                }
                break;
            case OPCODE_BTW:
                //printf("%.*s between %.*s and %.*s\n", 
                //        sorted.items[i].name.length, sorted.items[i].name.items,
                //        sorted.items[i].as.between.a.length, sorted.items[i].as.between.a.items,
                //        sorted.items[i].as.between.b.length, sorted.items[i].as.between.b.items);
                {
                    instruction_t* dep1 = find_instruction(&sorted, sorted.items[i].as.between.a);
                    instruction_t* dep2 = find_instruction(&sorted, sorted.items[i].as.between.b);
                    assert(dep1 != NULL && dep2 != NULL);
                    assert(dep1->opcode == OPCODE_ABS && dep2->opcode == OPCODE_ABS);
                    sorted.items[i].opcode = OPCODE_ABS;
                    sorted.items[i].as.absolute.lng = middle(dep1->as.absolute.lng, dep2->as.absolute.lng);
                    sorted.items[i].as.absolute.lat = middle(dep1->as.absolute.lat, dep2->as.absolute.lat);
                }
                break;
            case OPCODE_ABS:
                // printf("%.*s absolute\n", sorted.items[i].name.length, sorted.items[i].name.items);
                break;
        }
    }

    str_t shovel = {
        .items = "X",
        .length = strlen("X"),
    };

    instruction_t* shovel_instruction = find_instruction(&sorted, shovel);

    assert(shovel_instruction != NULL);
    assert(shovel_instruction->opcode == OPCODE_ABS);

    printf("SHOVEL at %d,%d\n", shovel_instruction->as.absolute.lng, shovel_instruction->as.absolute.lat);

    FILE* output = fopen("d7.data", "w");

    for (size_t i = 0; i < sorted.length; i++) {
        fprintf(output, "%d %d %.*s\n", sorted.items[i].as.absolute.lng, sorted.items[i].as.absolute.lat, sorted.items[i].name.length, sorted.items[i].name.items);
    }

    fclose(output);
    return 0;
}
