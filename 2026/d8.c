#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define START 100000000000000

typedef struct params {
    char* seed;
    size_t password_start;
    size_t password_length;
} params_t;

typedef struct str {
    const char* items;
    size_t length;
} str_t;

typedef struct strbuf {
    char* items;
    size_t length;
    size_t capacity;
} strbuf_t;

static void ensure_capacity(strbuf_t* buf, size_t capacity) {
    if (buf->capacity >= capacity) {
        return;
    }


    if (buf->items == NULL) {
        buf->items = malloc(sizeof(*buf->items) * capacity);
    } else {
        buf->items = realloc(buf->items, sizeof(*buf->items) * capacity); 
    }

    assert(buf->items != NULL);

    buf->capacity = capacity;
}

static size_t compute_capacity_from_expected_length(size_t seed_length, size_t expected_length) {
    double b = 0.5;
    double c = (double)seed_length - (double)expected_length;
    double res = -b + sqrt(b * b - 2 * c);

    return (size_t)res + 1;
}

static str_t generate_password(const params_t* params, strbuf_t* buf) {
    size_t expected_length = params->password_start + params->password_length;
    size_t increment_capacity = compute_capacity_from_expected_length(strlen(params->seed), expected_length);
    size_t increment = 0;

    ensure_capacity(buf, increment_capacity + params->password_length);

    char* increment_start = buf->items;
    char* increment_cur = buf->items;
    char* password_start = buf->items + increment_capacity;
    size_t offset = strlen(params->seed);

    strncpy(buf->items, params->seed, increment_capacity);
    
    while (offset < expected_length) {
        for (size_t i = 0; i <= increment && offset < expected_length; i++) {
            if (offset < increment_capacity*2) {
                increment_start[offset % increment_capacity] = increment_cur[(increment - i) % increment_capacity];
            }

            password_start[offset++ % params->password_length] = increment_cur[(increment - i) % increment_capacity];
        }
        increment++;
        if (++increment_cur == password_start)
            increment_cur = increment_start;
    }

    return (str_t) {
        .items = &buf->items[(params->password_start - 1) % increment_capacity],
        .length = params->password_length,
    };
}

int main() {
    params_t test_params = {
        .seed = "abcde",
        .password_start = 60,
        .password_length = 8,
    };

    params_t real_params = {
        .seed = "gwqjhscr",
        .password_start = 1591,
        .password_length = 16,
    };

    strbuf_t buf = {0};
    str_t password = generate_password(&test_params, &buf);
    printf("buf %.*s\n", buf.length, buf.items);
    printf("Password: %.*s\n", (int)password.length, password.items);

    password = generate_password(&real_params, &buf);
    printf("Password: %.*s\n", (int)password.length, password.items);

    return 0;
}

