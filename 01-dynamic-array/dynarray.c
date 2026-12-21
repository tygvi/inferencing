/*
 * 01-dynamic-array — Vec: a growing array of ints.
 *
 * Gate: init / push / free, ASan clean, zero leaks.
 * Fill in the TODO bodies by hand.
 */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;  // heap array
    size_t len; // elements used
    size_t cap; // room allocated
} Vec;

/* TODO: data = NULL, len = 0, cap = 0 (no allocation yet) */
void vec_init(Vec *v) {
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

/* TODO: if len == cap, grow first:
 *         new_cap = cap == 0 ? 4 : cap * 2
 *         realloc into a temp; return -1 if temp is NULL
 *       then store x, len++, return 0 */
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

/* TODO: free(data), then reset all three fields */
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
