#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>

#define MAX_EDGES 4

typedef struct graph {
    int* nodes;
    ssize_t** edges;
    size_t length;
} graph_t;

ssize_t* alloc_edges() {
    ssize_t* edges = malloc(sizeof(*edges) * MAX_EDGES);

    for (size_t i = 0; i < MAX_EDGES; i++) {
        edges[i] = -1;
    }

    return edges;
}

void push_edge(
        ssize_t **edges, 
        size_t src_index, 
        size_t dst_index) {
    if (edges[src_index] == NULL)
        edges[src_index] = alloc_edges();

    if (edges[dst_index] == NULL)
        edges[dst_index] = alloc_edges();

    // TODO: assert set
    for (size_t i = 0; i < MAX_EDGES; i++) {
        if (edges[src_index][i] == (ssize_t)dst_index)
            break;

        if (edges[src_index][i] < 0) {
            edges[src_index][i] = dst_index;
            break;
        }
    }

    for (size_t i = 0; i < MAX_EDGES; i++) {
        if (edges[dst_index][i] == (ssize_t)src_index)
            break;

        if (edges[dst_index][i] < 0) {
            edges[dst_index][i] = src_index;
            break;
        }
    }
}

void bubblesort(int* arr, size_t length) {
    for (size_t i = 0; i < length; i++) {
        for (size_t j = 0; j < length; j++) {
            if (arr[i] < arr[j]) {
                int tmp = arr[j];
                arr[j] = arr[i];
                arr[i] = tmp;
            }
        }
    }
}

size_t find_index(int* nodes, size_t length, int label) {
    // TODO: binary search
    for (size_t i = 0; i < length; i++) {
        if (nodes[i] == label) return i;
    }
printf("no index for %d\n", label);
    assert(false);
}

void parse(graph_t* graph, const char* raw) {
    int num = 0;
    int* nodes = calloc(3000, sizeof(int*));
    size_t capacity = 3000;
    size_t length = 0;

    for (size_t i = 0; raw[i] != '\0'; i++) {
        switch (raw[i]) {
            case '-': case ',': case '\n':
                for (size_t i = 0; i < length; i++) {
                    if (nodes[i] == num) {
                        num = 0;
                        goto next;
                    }
                }
                // TODO: grow array if needed
                assert(length < capacity);
                nodes[length++] = num;
                num = 0;
                break;
            default:
                assert(isdigit(raw[i]));
                num *= 10;
                num += raw[i] - '0';
                break;
        }
next:
    }

    bubblesort(nodes, length);

    ssize_t **edges = malloc(sizeof(int*) * length);
    size_t index;

    for (size_t i = 0; raw[i] != '\0'; i++) {
        switch(raw[i]) {
        case '\n':
            push_edge(
                    edges, 
                    index, 
                    find_index(nodes, length, num));

            num = 0;
            break;
        case ',':
            push_edge(
                    edges,
                    index,
                    find_index(nodes, length, num));

            num = 0;
            break;
        case '-':
            index = find_index(nodes, length, num);
            num = 0;
            break;
        default:
            assert(isdigit(raw[i]));
            num *= 10;
            num += raw[i] - '0';
            break;
        }
    }

    graph->nodes = nodes;
    graph->edges = edges;
    graph->length = length;
}

char* read_file(const char* path) {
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

size_t count_edges(ssize_t* node_edges) {
    size_t edge_count = 0;

    while (edge_count < MAX_EDGES && node_edges[edge_count] >= 0) {
        edge_count++;
    }

    return edge_count;
}

size_t find_corner(const graph_t* graph) {
    for (size_t i = 0; i < graph->length; i++) {
        if (count_edges(graph->edges[i]) == 2)
            return i;
    }

    assert(false);
}

size_t measure(
        const graph_t* graph,
        size_t corner_index,
        size_t index) {
    size_t size = 0;
    size_t prev = corner_index;

    while (true) {
        for (size_t i = 0; i < MAX_EDGES && graph->edges[index][i] >= 0; i++) {
            if (graph->edges[index][i] == prev) continue;
printf("checking %d\n", graph->nodes[graph->edges[index][i]]);
            switch (count_edges(graph->edges[graph->edges[index][i]])) {
                case 2:
                    return size + 3;
                case 3:
                    size++;
                    prev = index;
                    index = graph->edges[index][i];
                    goto next;
            }
        }

next:
    }
}

void compute_matrix_size(
        const graph_t* graph, 
        size_t corner_index, 
        size_t* w, 
        size_t* h) {
    *w = measure(graph, corner_index, graph->edges[corner_index][0]);
    *h = measure(graph, corner_index, graph->edges[corner_index][1]);
}

size_t find_connected(
        const graph_t* graph,
        size_t a,
        size_t b,
        size_t except) {
    ssize_t* a_edges = graph->edges[a];
    ssize_t* b_edges = graph->edges[b];

    for (size_t i = 0; i < MAX_EDGES; i++) {
        if (a_edges[i] == except) continue;
        for (size_t j = 0; j < MAX_EDGES; j++){
            if (a_edges[i] == b_edges[j]) {
                assert(a_edges[i] >= 0);
                return a_edges[i];
            }
        }
    }
    assert(false);
}

void fill_matrix(
        const graph_t* graph,
        size_t corner,
        size_t* matrix,
        size_t w,
        size_t h) {
    matrix[0] = corner;
    matrix[1] = graph->edges[corner][0];
    matrix[w] = graph->edges[corner][1];

    for (size_t x = 2; x < w; x++) {
        ssize_t* es = graph->edges[matrix[x-1]];
        for (size_t i = 0; i < MAX_EDGES && es[i] >= 0; i++) {
            if (matrix[x-2] == es[i]) continue;
            switch (count_edges(graph->edges[es[i]])) {
                case 2: case 3:
                    matrix[x] = es[i];
                    goto next1;
            }
        }
next1:
    }
    for (size_t y = 2; y < h; y++) {
        ssize_t* es = graph->edges[matrix[y*w-w]];
        for (size_t i = 0; i < MAX_EDGES && es[i] >= 0; i++) {
            if (matrix[y*w-w-w] == es[i]) continue;
            switch (count_edges(graph->edges[es[i]])) {
                case 2: case 3:
                    matrix[y*w] = es[i];
                    goto next2;
            }
        }
next2:
    }

    for (size_t y = 1; y < h; y++) {
        for (size_t x = 1; x < w; x++) {
            size_t a = matrix[y*w+x-1];
            size_t b = matrix[y*w-w+x];
            size_t c = matrix[y*w-w+x-1];
            matrix[y*w+x] = find_connected(graph, a, b, c);
        }
    }
}

int main() {
    char* buf = read_file("d6.txt");    

    if (buf == NULL) return 1;

    graph_t graph = {0};

    parse(&graph, buf);

    for (size_t i = 0; i < graph.length; i++) {
        size_t edge_count = 0;

        while (edge_count < MAX_EDGES && graph.edges[i][edge_count] >= 0) {
            edge_count += 1;
        }

        printf("node %d has %zu edges\n", graph.nodes[i], edge_count);
    }

    size_t corner_index = find_corner(&graph);
    printf("corner %d\n", graph.nodes[corner_index]);
    size_t w, h;

    compute_matrix_size(&graph, corner_index, &w, &h);

    printf("matrix size %zu %zu\n", w, h);

    assert(w % 2 == 1);
    assert(h % 2 == 1);

    size_t* matrix = calloc(w * h, sizeof(*matrix));

    fill_matrix(&graph, corner_index, matrix, w, h);
    for (size_t y = 0; y < h; y++) {
        for (size_t x = 0; x < w; x++) {
            printf("%4d|", graph.nodes[matrix[y*w+x]]);
        }
        printf("\n");
    }

    size_t x = w / 2;
    size_t y = h / 2;

    printf("center %d\n", graph.nodes[matrix[y*w+x]]);

    return 0;
}


