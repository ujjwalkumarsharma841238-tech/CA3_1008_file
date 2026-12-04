// Move all zeroes to the end of an array while maintaining the order of the elements.

void moveZeroes(int* nums, int numsSize) {
    int nextNonZero = 0;

    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != 0) {
            int temp = nums[nextNonZero];
            nums[nextNonZero] = nums[i];
            nums[i] = temp;
            nextNonZero++;
        }
    }
}