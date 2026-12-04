// find all unique triplets in an array whose sum is zero .
// Hard 

#include <stdlib.h>
#include <stdbool.h>

static int compareInts(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/*
 * Returns an array of triplets.
 * Set *returnSize to the number of triplets.
 * Set *returnColumnSizes[i] to 3 for each triplet.
 * The caller is responsible for freeing the returned memory.
 */
int** threeSum(int* nums, int numsSize,
               int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (numsSize < 3) {
        return NULL;
    }

    qsort(nums, numsSize, sizeof(int), compareInts);

    int capacity = 16;
    int **result = malloc(capacity * sizeof(int *));
    int *columnSizes = malloc(capacity * sizeof(int));

    if (result == NULL || columnSizes == NULL) {
        free(result);
        free(columnSizes);
        return NULL;
    }

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;  // Skip duplicate first values
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + nums[left] + nums[right];

            if (sum == 0) {
                if (*returnSize == capacity) {
                    capacity *= 2;

                    int **newResult =
                        realloc(result, capacity * sizeof(int *));
                    if (newResult == NULL) {
                        for (int k = 0; k < *returnSize; k++) {
                            free(result[k]);
                        }
                        free(result);
                        free(columnSizes);
                        *returnSize = 0;
                        return NULL;
                    }
                    result = newResult;

                    int *newColumnSizes =
                        realloc(columnSizes, capacity * sizeof(int));
                    if (newColumnSizes == NULL) {
                        for (int k = 0; k < *returnSize; k++) {
                            free(result[k]);
                        }
                        free(result);
                        free(columnSizes);
                        *returnSize = 0;
                        return NULL;
                    }
                    columnSizes = newColumnSizes;
                }

                result[*returnSize] = malloc(3 * sizeof(int));
                if (result[*returnSize] == NULL) {
                    for (int k = 0; k < *returnSize; k++) {
                        free(result[k]);
                    }
                    free(result);
                    free(columnSizes);
                    *returnSize = 0;
                    return NULL;
                }

                result[*returnSize][0] = nums[i];
                result[*returnSize][1] = nums[left];
                result[*returnSize][2] = nums[right];
                columnSizes[*returnSize] = 3;
                (*returnSize)++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) {
                    left++;  // Skip duplicate second values
                }
                while (left < right && nums[right] == nums[right + 1]) {
                    right--; // Skip duplicate third values
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnColumnSizes = columnSizes;
    return result;
}