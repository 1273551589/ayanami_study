#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int length;
} IntArray;

static void exit_if_null(void *ptr)
{
    if (ptr == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
}

static IntArray copy_array(const int source[], int length)
{
    IntArray result;
    int i;

    result.length = length;
    result.data = (int *)malloc(sizeof(int) * length);
    exit_if_null(result.data);

    for (i = 0; i < length; i++) {
        result.data[i] = source[i];
    }

    return result;
}

static IntArray merge_two_arrays(const IntArray *left, const IntArray *right)
{
    IntArray result;
    int i = 0;
    int j = 0;
    int k = 0;

    result.length = left->length + right->length;
    result.data = (int *)malloc(sizeof(int) * result.length);
    exit_if_null(result.data);

    while (i < left->length && j < right->length) {
        if (left->data[i] <= right->data[j]) {
            result.data[k++] = left->data[i++];
        } else {
            result.data[k++] = right->data[j++];
        }
    }

    while (i < left->length) {
        result.data[k++] = left->data[i++];
    }

    while (j < right->length) {
        result.data[k++] = right->data[j++];
    }

    return result;
}

static IntArray merge_range(const IntArray arrays[], int left, int right)
{
    int middle;
    IntArray left_part;
    IntArray right_part;
    IntArray result;

    if (left == right) {
        return copy_array(arrays[left].data, arrays[left].length);
    }

    middle = (left + right) / 2;
    left_part = merge_range(arrays, left, middle);
    right_part = merge_range(arrays, middle + 1, right);
    result = merge_two_arrays(&left_part, &right_part);

    free(left_part.data);
    free(right_part.data);

    return result;
}

static IntArray merge_k_arrays(const IntArray arrays[], int count)
{
    IntArray empty_result;

    if (count <= 0) {
        empty_result.data = NULL;
        empty_result.length = 0;
        return empty_result;
    }

    return merge_range(arrays, 0, count - 1);
}

static void print_array(const IntArray *array)
{
    int i;

    printf("{");
    for (i = 0; i < array->length; i++) {
        printf("%d", array->data[i]);
        if (i != array->length - 1) {
            printf(", ");
        }
    }
    printf("}\n");
}

static void run_test_1(void)
{
    int a1[] = {3, 13};
    int a2[] = {8, 10, 11};
    int a3[] = {9, 15};
    IntArray arrays[3];
    IntArray answer;

    arrays[0].data = a1;
    arrays[0].length = 2;
    arrays[1].data = a2;
    arrays[1].length = 3;
    arrays[2].data = a3;
    arrays[2].length = 2;

    printf("Test 1 input: {{3, 13}, {8, 10, 11}, {9, 15}}\n");
    answer = merge_k_arrays(arrays, 3);
    printf("Test 1 output: ");
    print_array(&answer);
    free(answer.data);
}

static void run_test_2(void)
{
    int a1[] = {1, 5};
    int a2[] = {2, 3, 4};
    IntArray arrays[2];
    IntArray answer;

    arrays[0].data = a1;
    arrays[0].length = 2;
    arrays[1].data = a2;
    arrays[1].length = 3;

    printf("Test 2 input: {{1, 5}, {2, 3, 4}}\n");
    answer = merge_k_arrays(arrays, 2);
    printf("Test 2 output: ");
    print_array(&answer);
    free(answer.data);
}

int main(void)
{
    printf("Merge K Sorted Arrays by Divide and Conquer\n");

    run_test_1();
    printf("\n");
    run_test_2();

    return 0;
}
