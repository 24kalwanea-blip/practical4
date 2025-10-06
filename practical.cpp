#include <stdio.h>
#include <stdlib.h>

// Subarray structure to hold the start, end indices and the sum of the subarray
typedef struct {
    int start;
    int end;
    int sum;
} Subarray;

// Function to find the maximum of two numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Function to find the maximum sum subarray that crosses the midpoint of the array
Subarray maxCrossingSubarray(int arr[], int low, int mid, int high, int constraint) {
    int left_sum = 0, sum = 0, best_left = -1;

    // Find the best left subarray (within the constraint)
    for (int i = mid; i >= low; i--) {
        sum += arr[i];
        if (sum <= constraint && sum > left_sum) {
            left_sum = sum;
            best_left = i;
        }
    }

    int right_sum = 0;
    sum = 0;
    int best_right = -1;

    // Find the best right subarray (within the constraint)
    for (int j = mid + 1; j <= high; j++) {
        sum += arr[j];
        if (sum + left_sum <= constraint && sum > right_sum) {
            right_sum = sum;
            best_right = j;
        }
    }

    Subarray result;
    if (best_left == -1 && best_right == -1) {
        result.start = -1;
        result.end = -1;
        result.sum = 0;
    } else {
        result.start = (best_left == -1) ? mid + 1 : best_left;
        result.end = (best_right == -1) ? mid : best_right;
        result.sum = left_sum + right_sum;
    }
    return result;
}

// Divide and Conquer approach to find the subarray with the maximum sum under a constraint
Subarray maxSubarrayDC(int arr[], int low, int high, int constraint) {
    if (low > high) {
        Subarray empty = {-1, -1, 0};
        return empty;
    }

    if (low == high) {
        if (arr[low] <= constraint) {
            Subarray single = {low, low, arr[low]};
            return single;
        } else {
            Subarray empty = {-1, -1, 0};
            return empty;
        }
    }

    int mid = (low + high) / 2;

    // Recursively find the best subarrays in the left, right, and crossing parts
    Subarray left = maxSubarrayDC(arr, low, mid, constraint);
    Subarray right = maxSubarrayDC(arr, mid + 1, high, constraint);
    Subarray cross = maxCrossingSubarray(arr, low, mid, high, constraint);

    // Find the best subarray out of the left, right, and crossing subarrays
    Subarray best = left;
    if (right.sum > best.sum) best = right;
    if (cross.sum > best.sum) best = cross;

    return best;
}

int main() {
    int n, constraint;

    // Input number of elements and the resource array
    printf("Enter number of tasks: ");
    scanf("%d", &n);

    int *resources = (int*)malloc(n * sizeof(int));
    if (resources == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Enter resources array:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &resources[i]);
    }

    // Input the constraint
    printf("Enter resource constraint: ");
    scanf("%d", &constraint);

    // Call the divide and conquer function to find the best subarray under the constraint
    Subarray ans = maxSubarrayDC(resources, 0, n - 1, constraint);

    // Output the result
    if (ans.start == -1) {
        printf("No feasible subarray found under the constraint.\n");
    } else {
        printf("Best subarray (indices %d to %d): sum = %d\n", ans.start, ans.end, ans.sum);
        printf("Elements: ");
        for (int i = ans.start; i <= ans.end; i++) {
            printf("%d ", resources[i]);
        }
        printf("\n");
    }

    // Free allocated memory
    free(resources);

    return 0;
}
