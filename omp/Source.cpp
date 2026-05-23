#include <stdio.h>
#include <omp.h>

#define MAX 100

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int arr[MAX], arr1[MAX], arr2[MAX];
    int n, i;
    int max, min;

    printf("Enter number of elements: ");
    scanf_s("%d", &n);

    printf("Enter elements:\n");
    for (i = 0; i < n; i++) {
        scanf_s("%d", &arr[i]);
        arr1[i] = arr[i];
        arr2[i] = arr[i];
    }

    max = arr[0];
    min = arr[0];

#pragma omp parallel sections shared(arr, arr1, arr2, n, max, min) private(i)
    {
        // Section 1: Find Max
#pragma omp section
        {
            int tid = omp_get_thread_num();
            printf("\nThread %d is finding MAX\n", tid);

            int local_max = arr[0];
            for (i = 1; i < n; i++) {
                if (arr[i] > local_max)
                    local_max = arr[i];
            }

#pragma omp critical
            {
                max = local_max;
            }
        }

        // Section 2: Find Min
#pragma omp section
        {
            int tid = omp_get_thread_num();
            printf("\nThread %d is finding MIN\n", tid);

            int local_min = arr[0];
            for (i = 1; i < n; i++) {
                if (arr[i] < local_min)
                    local_min = arr[i];
            }

#pragma omp critical
            {
                min = local_min;
            }
        }

        // Section 3: Bubble Sort
#pragma omp section
        {
            int tid = omp_get_thread_num();
            printf("\nThread %d is performing BUBBLE SORT\n", tid);

            bubbleSort(arr1, n);
        }

        // Section 4: Insertion Sort
#pragma omp section
        {
            int tid = omp_get_thread_num();
            printf("\nThread %d is performing INSERTION SORT\n", tid);

            insertionSort(arr2, n);
        }
    }

    printf("\n\nMaximum: %d", max);
    printf("\nMinimum: %d", min);

    printf("\n\nBubble Sorted Array:\n");
    for (i = 0; i < n; i++)
        printf("%d ", arr1[i]);

    printf("\n\nInsertion Sorted Array:\n");
    for (i = 0; i < n; i++)
        printf("%d ", arr2[i]);

    return 0;
}