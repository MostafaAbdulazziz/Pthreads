#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 10000 

// Struct for thread arguments
typedef struct {
    int left;
    int right;
    int *arr;
} ThreadArgs;

// Merge function (same as your original)
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void* threaded_merge_sort(void* arg) {

    // you have to Implement the full function to be using the merge function
    // and to call it in the main
    ThreadArgs* args = (ThreadArgs*)arg;
    int left = args->left;
    int right = args->right;
    int *arr = args->arr;
    
    // Base case
    if (left >= right) {
        pthread_exit(NULL);
    }
    
    int mid = left + (right - left) / 2;
    
    // Create arguments for the two sub-arrays
    ThreadArgs left_args = {left, mid, arr};
    ThreadArgs right_args = {mid + 1, right, arr};
    
    // Create two threads for sorting the left and right halves
    pthread_t left_thread, right_thread;
    
    pthread_create(&left_thread, NULL, threaded_merge_sort, &left_args);
    pthread_create(&right_thread, NULL, threaded_merge_sort, &right_args);
    
    // Wait for both threads to complete
    pthread_join(left_thread, NULL);
    pthread_join(right_thread, NULL);
    
    // Merge the two sorted halves
    merge(arr, left, mid, right);
    
    pthread_exit(NULL);
}

int main() {
    FILE* file = fopen("sample_input_merge.txt", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);
    int arr[MAX];
    for (int i = 0; i < n; i++) {
        fscanf(file, "%d", &arr[i]); 
    }
    fclose(file);

    // Make the required changes inorder to be able to call the Thread fn
    /*You code*/

    // Create the initial thread arguments
    ThreadArgs args = {0, n - 1, arr};
    
    // Create the initial thread to start the merge sort
    pthread_t initial_thread;
    pthread_create(&initial_thread, NULL, threaded_merge_sort, &args);
    
    // Wait for the sorting to complete
    pthread_join(initial_thread, NULL);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
