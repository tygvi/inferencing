
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;  // heap array
    size_t len; // elements used
    size_t cap; // room allocated
} Vec;

void vec_init(Vec *v) {
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

int vec_push(Vec *v, int x) {
    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        int *tmp = realloc(v->data, new_cap * sizeof *tmp);
        if (!tmp)
            return -1;
        v->data = tmp;
        v->cap = new_cap;
    }
    v->data[v->len] = x;
    v->len++;
    return 0;
}

void vec_free(Vec *v) {
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

int main(void) {
    Vec v;
    vec_init(&v);
    vec_push(&v, 42);
    vec_push(&v, 7);
    printf("%d %d\n", v.data[0], v.data[1]);
    vec_free(&v);
    return 0;
}
