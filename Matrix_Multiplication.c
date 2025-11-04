#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

// Struct Matrix_DataType
typedef struct {
    int rows;
    int cols;
    int **data;
} Matrix;

// Struct for thread arguments (per element-wise)
typedef struct {
    Matrix *mat1;
    Matrix *mat2;
    Matrix *result;
    int row;
    int col;
} ElementArgs;

// Struct for thread arguments (per row-wise)
typedef struct {
    Matrix *mat1;
    Matrix *mat2;
    Matrix *result;
    int row;
} RowArgs;

// Function to allocate matrix
Matrix* createMatrix(int rows, int cols) {
    Matrix *mat = (Matrix*)malloc(sizeof(Matrix));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        mat->data[i] = (int*)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            mat->data[i][j] = 0;
        }
    }
    return mat;
}

// Function to free matrix
void freeMatrix(Matrix *mat) {
    if (mat) {
        for (int i = 0; i < mat->rows; i++) {
            free(mat->data[i]);
        }
        free(mat->data);
        free(mat);
    }
}

// Function to read matrices from file
int readMatrices(Matrix **mat1, Matrix **mat2) {
    FILE *file = fopen("sample_input_mat.txt", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }
    
    int rows1, cols1, rows2, cols2;
    
    // Read first matrix dimensions
    fscanf(file, "%d %d", &rows1, &cols1);
    *mat1 = createMatrix(rows1, cols1);
    
    // Read first matrix data
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols1; j++) {
            fscanf(file, "%d", &(*mat1)->data[i][j]);
        }
    }
    
    // Read second matrix dimensions
    fscanf(file, "%d %d", &rows2, &cols2);
    *mat2 = createMatrix(rows2, cols2);
    
    // Read second matrix data
    for (int i = 0; i < rows2; i++) {
        for (int j = 0; j < cols2; j++) {
            fscanf(file, "%d", &(*mat2)->data[i][j]);
        }
    }
    
    fclose(file);
    
    // Check if multiplication is possible
    if (cols1 != rows2) {
        printf("Error: Matrices inner dimensions must be same.\n");
        return 1;
    }
    
    return 0;   
}

// Function to print matrix
void printMatrix(Matrix *mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d", mat->data[i][j]);
            if (j < mat->cols - 1) printf(" ");
        }
        printf("\n");
    }
}


// Thread function for computing one element
void* computeElement(void* arg) {
    ElementArgs *params = (ElementArgs*)arg;
    int total = 0;
    int r = params->row;
    int c = params->col;
    
    for (int k = 0; k < params->mat1->cols; k++) {
        total += params->mat1->data[r][k] * params->mat2->data[k][c];
    }
    
    params->result->data[r][c] = total;
    
    free(params);
    pthread_exit(NULL);
}

// Thread function for computing one row
void* computeRow(void* arg) {
    RowArgs *params = (RowArgs*)arg;
    int r = params->row;
    
    for (int c = 0; c < params->result->cols; c++) {
        int total = 0;
        for (int k = 0; k < params->mat1->cols; k++) {
            total += params->mat1->data[r][k] * params->mat2->data[k][c];
        }
        params->result->data[r][c] = total;
    }
    
    free(params);
    pthread_exit(NULL);
}

// Method 1: One thread per element
void multiplyMatricesPerElement(Matrix *mat1, Matrix *mat2, Matrix **result) {
    *result = createMatrix(mat1->rows, mat2->cols);
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    int num_threads = mat1->rows * mat2->cols;
    pthread_t *tid = (pthread_t*)malloc(num_threads * sizeof(pthread_t));
    int idx = 0;
    
    for (int i = 0; i < mat1->rows; i++) {
        for (int j = 0; j < mat2->cols; j++) {
            ElementArgs *params = (ElementArgs*)malloc(sizeof(ElementArgs));
            params->mat1 = mat1;
            params->mat2 = mat2;
            params->result = *result;
            params->row = i;
            params->col = j;
            
            pthread_create(&tid[idx], NULL, computeElement, params);
            idx++;
        }
    }
    
    for (int i = 0; i < num_threads; i++) {
        pthread_join(tid[i], NULL);
    }
    
    gettimeofday(&end, NULL);
    
    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_usec - start.tv_usec) / 1000000.0;
    
    printf("END1 %f\n", time_taken);
    
    free(tid);
}

// Method 2: One thread per row
void multiplyMatricesPerRow(Matrix *mat1, Matrix *mat2, Matrix **result) {
    *result = createMatrix(mat1->rows, mat2->cols);
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    
    pthread_t *tid = (pthread_t*)malloc(mat1->rows * sizeof(pthread_t));
    
    for (int i = 0; i < mat1->rows; i++) {
        RowArgs *params = (RowArgs*)malloc(sizeof(RowArgs));
        params->mat1 = mat1;
        params->mat2 = mat2;
        params->result = *result;
        params->row = i;
        
        pthread_create(&tid[i], NULL, computeRow, params);
    }
    
    for (int i = 0; i < mat1->rows; i++) {
        pthread_join(tid[i], NULL);
    }
    
    gettimeofday(&end, NULL);
    
    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_usec - start.tv_usec) / 1000000.0;
    
    printf("END2 %f\n", time_taken);
    
    free(tid);
}

int main() {

    Matrix *mat1, *mat2, *result1, *result2;

    // Read matrices from file
    if (readMatrices(&mat1, &mat2) != 0) {
        fprintf(stderr, "Error reading matrices\n");
        return 1;
    }

    // Method 1: Per element
    multiplyMatricesPerElement(mat1, mat2, &result1);
    printMatrix(result1);

    // Method 2: Per row
    multiplyMatricesPerRow(mat1, mat2, &result2);
    printMatrix(result2);

    // Cleanup
    freeMatrix(mat1);
    freeMatrix(mat2);
    freeMatrix(result1);
    freeMatrix(result2);

    return 0;
}