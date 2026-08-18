#include "tensor.h"

struct Tensor *create_tensor(int rows, int cols) {
    // Allocate memory for the tensor structure
    struct Tensor *t = (struct Tensor *)malloc(sizeof(struct Tensor));
    if (t == NULL) {
        printf("ERROR: Memory allocation failed for tensor structure!\n");
        return NULL;
    }
    
    t->rows = rows;
    t->cols = cols;
    
    // Allocate contiguous memory for the 1D data ribbon (flattened 2D matrix)
    t->data = (float *)malloc(rows * cols * sizeof(float));
    if (t->data == NULL) {
        printf("ERROR: Memory allocation failed for tensor data!\n");
        free(t);
        return NULL;
    }
    
    return t;
}

void destroy_tensor(struct Tensor *t) {
    if (t != NULL) {
        if (t->data != NULL) {
            free(t->data); // Free the data ribbon first
        }
        free(t); // Then free the structure itself
    }
}

void insert_value(struct Tensor *t, int row, int col, float value) {
    // Boundary check (defensive programming)
    if (row < 0 || row >= t->rows || col < 0 || col >= t->cols) {
        printf("ERROR: Indices out of bounds!\n");
        return;
    }
    
    // Map 2D coordinates to 1D index: (row * total_columns) + col
    int index = (row * t->cols) + col;
    t->data[index] = value;
}

struct Tensor *add_tensors(struct Tensor *t1, struct Tensor *t2) {
    // Check if dimensions match
    if (t1->rows != t2->rows || t1->cols != t2->cols) {
        printf("ERROR: Cannot add tensors with different dimensions!\n");
        return NULL;
    }
    
    // Create container for the result
    struct Tensor *result = create_tensor(t1->rows, t1->cols);
    if (result == NULL) return NULL;

    // Element-wise addition traversing the 1D ribbon
    for (int i = 0; i < (t1->rows * t1->cols); i++) {
        result->data[i] = t1->data[i] + t2->data[i];
    }
    
    return result;
}

void multiply_scalar(struct Tensor *t, float scalar) {
    // Multiply each element by the scalar in-place
    for (int i = 0; i < (t->rows * t->cols); i++) {
        t->data[i] *= scalar;
    }
}

struct Tensor *transpose_tensor(struct Tensor *t) {
    // Create a new tensor with inverted dimensions (cols x rows)
    struct Tensor *result = create_tensor(t->cols, t->rows);
    if (result == NULL) return NULL;

    // Traverse original grid and map to transposed indices
    for (int i = 0; i < t->rows; i++) {
        for (int j = 0; j < t->cols; j++) {
            int orig_index = (i * t->cols) + j;
            int res_index = (j * result->cols) + i;
            
            result->data[res_index] = t->data[orig_index];
        }
    }

    return result;
}

void print_tensor(struct Tensor *t) {
    printf("Tensor [%d x %d]:\n", t->rows, t->cols);
    
    for (int i = 0; i < t->rows; i++) {
        for (int j = 0; j < t->cols; j++) {
            int index = (i * t->cols) + j;
            printf("%.2f \t", t->data[index]);
        }
        printf("\n"); // New line at the end of each row
    }
    printf("\n");
}