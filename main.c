#include "tensor.h"

int main() {
    printf("=== LIGHTWEIGHT C TENSOR ENGINE TEST ===\n\n");

    // 1. Create two 2x3 tensors
    struct Tensor *t1 = create_tensor(2, 3);
    struct Tensor *t2 = create_tensor(2, 3);

    // 2. Populate tensor t1
    insert_value(t1, 0, 0, 1.0);
    insert_value(t1, 0, 1, 2.0);
    insert_value(t1, 0, 2, 3.0);
    insert_value(t1, 1, 0, 4.0);
    insert_value(t1, 1, 1, 5.0);
    insert_value(t1, 1, 2, 6.0);

    // 3. Populate tensor t2
    insert_value(t2, 0, 0, 10.0);
    insert_value(t2, 0, 1, 20.0);
    insert_value(t2, 0, 2, 30.0);
    insert_value(t2, 1, 0, 40.0);
    insert_value(t2, 1, 1, 50.0);
    insert_value(t2, 1, 2, 60.0);

    printf("Initial Tensor 1:\n");
    print_tensor(t1);

    printf("Initial Tensor 2:\n");
    print_tensor(t2);

    // 4. Test Addition
    struct Tensor *sum_result = add_tensors(t1, t2);
    if (sum_result != NULL) {
        printf("Result of Addition (t1 + t2):\n");
        print_tensor(sum_result);
    }

    // 5. Test Scalar Multiplication
    printf("Multiplying Tensor 1 by scalar 2.0:\n");
    multiply_scalar(t1, 2.0);
    print_tensor(t1);

    // 6. Test Transposition
    struct Tensor *transposed = transpose_tensor(t2);
    if (transposed != NULL) {
        printf("Transposed Tensor 2 (3 x 2):\n");
        print_tensor(transposed);
    }

    // 7. Clean up memory safely (preventing memory leaks)
    destroy_tensor(t1);
    destroy_tensor(t2);
    destroy_tensor(sum_result);
    destroy_tensor(transposed);

    printf("Memory successfully cleaned up. Program finished.\n");
    return 0;
}