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

Tensor *tensor_add(Tensor *a, Tensor *b)
{
    if (a == NULL || b == NULL)
        return NULL;
    if (a->rows != b->rows || a->cols != b->cols)
        return NULL;

    Tensor *r = tensor_create(a->rows, a->cols);
    if (r == NULL)
        return NULL;

    for (size_t i = 0; i < a->rows * a->cols; i++) {
        r->data[i] = a->data[i] + b->data[i];
    }
    return r;
}

Tensor *tensor_matmul(Tensor *a, Tensor *b)
{
    if (a == NULL || b == NULL)
        return NULL;
    if (a->cols != b->rows)
        return NULL;

    Tensor *r = tensor_create(a->rows, b->cols);
    if (r == NULL)
        return NULL;

    for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < b->cols; j++) {
            for (size_t k = 0; k < a->cols; k++) {
                r->data[i * r->cols + j] += a->data[i * a->cols + k] * b->data[k * b->cols + j];
            }
        }
    }
    return r;
}

static void print_tensor(Tensor *t, const char *label) {
    printf("%s:\n", label);
    for (size_t r = 0; r < t->rows; r++) {
        for (size_t c = 0; c < t->cols; c++) {
            float x = 0;
            tensor_get(t, r, c, &x);
            printf("%g ", x);
        }
        printf("\n");
    }
}

int main(void) {
    Tensor *a = tensor_create(2, 3);
    Tensor *b = tensor_create(3, 2);
    if (!a || !b) {
        tensor_free(a);
        tensor_free(b);
        return 1;
    }

    for (size_t i = 0; i < 6; i++) {
        tensor_set(a, i / 3, i % 3, (float)(i + 1));
        tensor_set(b, i / 2, i % 2, (float)(i + 1));
    }

    Tensor *p = tensor_matmul(a, b);
    if (!p) {
        tensor_free(a);
        tensor_free(b);
        return 1;
    }
    print_tensor(p, "A x B (expect 22 28 / 49 64)");

    Tensor *s = tensor_add(a, a);
    if (!s) {
        tensor_free(a);
        tensor_free(b);
        tensor_free(p);
        return 1;
    }
    print_tensor(s, "A + A (expect 2 4 6 / 8 10 12)");

    tensor_free(a);
    tensor_free(b);
    tensor_free(p);
    tensor_free(s);
    return 0;
}
