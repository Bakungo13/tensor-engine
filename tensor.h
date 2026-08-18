#ifndef TENSOR_H
#define TENSOR_H

#include <stdio.h>
#include <stdlib.h>

struct Tensor {
    int rows;
    int cols;
    float *data;
};

// Function declarations
struct Tensor *create_tensor(int rows, int cols);
void destroy_tensor(struct Tensor *t);
void insert_value(struct Tensor *t, int row, int col, float value);
struct Tensor *add_tensors(struct Tensor *t1, struct Tensor *t2);
void multiply_scalar(struct Tensor *t, float scalar);
struct Tensor *transpose_tensor(struct Tensor *t);
void print_tensor(struct Tensor *t);

#endif