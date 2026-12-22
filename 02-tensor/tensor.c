#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct {
    float *data;
    size_t rows, cols;
} Tensor;

Tensor *tensor_create(size_t rows, size_t cols) {
    Tensor *t = malloc(sizeof *t);
    if (!t)
        return NULL;
    t->rows = rows;
    t->cols = cols;
    t->data = calloc(rows * cols, sizeof *t->data);
    return t;
}

void tensor_free(Tensor *t) {
    if (!t)
        return;
    free(t->data);
    free(t);
}

int tensor_set(Tensor *t, size_t r, size_t c, float x) {
    if (t == NULL)
        return -1;
    else if (r >= t->rows)
        return -1;
    else if (c >= t->cols)
        return -1;
    else
        t->data[r * t->cols + c] = x;
    return 0;
}

int tensor_get(Tensor *t, size_t r, size_t c, float *out) {
    if (out == NULL)
        return -1;
    else if (t == NULL)
        return -1;
    else if (r >= t->rows)
        return -1;
    else if (c >= t->cols)
        return -1;
    else {
        *out = t->data[r * t->cols + c];
        return 0;
    }
}

int main() {

    Tensor *t = tensor_create(2, 3);
    if (t == NULL)
        return 1;

    for (int i = 1; i <= 6; i++) {
        tensor_set(t, (i - 1) / 3, (i - 1) % 3, i);
    }

    for (int i = 0; i < 6; i++) {
        float x;
        tensor_get(t, i / 3, i % 3, &x);
        printf("%g ", x);
        if (i == 2)
            printf("\n");
    }
    printf("\n");
    tensor_free(t);
    return 0;
}
