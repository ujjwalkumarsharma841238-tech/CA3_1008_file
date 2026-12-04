// create an array where each element is the product of all other elements except itself .
// Hard

int* productExceptSelf(int* nums, int numsSize,
                       int* returnSize) {
    *returnSize = numsSize;

    int* answer = malloc(numsSize * sizeof(int));
    if (answer == NULL) {
        *returnSize = 0;
        return NULL;
    }

    int prefix = 1;

    // Product of all values to the left of each position
    for (int i = 0; i < numsSize; i++) {
        answer[i] = prefix;
        prefix *= nums[i];
    }

    int suffix = 1;

    // Multiply by the product of all values to the right
    for (int i = numsSize - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= nums[i];
    }

    return answer;
}