// Given numbers from 0 to n with one number missing,find the missing number .

int missingNumber(int* nums, int numsSize) {
    int n = numsSize;
    long long expected = (long long)n * (n + 1) / 2;
    long long actual = 0;

    for (int i = 0; i < numsSize; i++) {
        actual += nums[i];
    }

    return (int)(expected - actual);
}