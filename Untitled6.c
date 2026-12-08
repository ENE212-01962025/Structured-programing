#include <stdio.h>

#define BUFFER_SIZE 5
#define ROWS 6
#define COLS 4

/* ---------- Helper: read n and fill an array ---------- */
static int read_size(const char *prompt) {
    int n;
    printf("%s", prompt);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid size.\n");
        return 0;
    }
    return n;
}

static void read_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("element - %d : ", i);
        scanf("%d", &arr[i]);
    }
}

/* ---------- 1. Array Reverse Display ---------- */
void task1(void) {
    int n = read_size("Input the number of elements to store in the array :");
    if (!n) return;
    int arr[n];
    printf("Input %d number of elements in the array :\n", n);
    read_array(arr, n);

    printf("\nThe values store into the array are : ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\nThe values store into the array in reverse are : ");
    for (int i = n - 1; i >= 0; i--) printf("%d ", arr[i]);
    printf("\n");
}

/* ---------- 2. Array Sum Calculation ---------- */
void task2(void) {
    int n = read_size("Input the number of elements to be stored in the array :");
    if (!n) return;
    int arr[n], sum = 0;
    printf("Input %d elements in the array :\n", n);
    read_array(arr, n);
    for (int i = 0; i < n; i++) sum += arr[i];
    printf("Sum of all elements stored in the array is : %d\n", sum);
}

/* ---------- 3. Print Unique Elements ---------- */
void task3(void) {
    printf("Print all unique elements of an array:\n");
    printf("------------------------------------------\n");
    int n = read_size("Input the number of elements to be stored in the array: ");
    if (!n) return;
    int arr[n];
    printf("Input %d elements in the array :\n", n);
    read_array(arr, n);

    printf("The unique elements found in the array are: ");
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++)
            if (arr[i] == arr[j]) count++;
        if (count == 1) printf("%d ", arr[i]);
    }
    printf("\n");
}

/* ---------- 4. Find Maximum & Minimum ---------- */
void task4(void) {
    int n = read_size("Input the number of elements to be stored in the array :");
    if (!n) return;
    int arr[n];
    printf("Input %d elements in the array :\n", n);
    read_array(arr, n);

    int max = arr[0], min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }
    printf("Maximum element is : %d\n", max);
    printf("Minimum element is : %d\n", min);
}

/* ---------- 5. Sort Array Ascending ---------- */
void task5(void) {
    int n = read_size("Input the size of array : ");
    if (!n) return;
    int arr[n];
    printf("Input %d elements in the array :\n", n);
    read_array(arr, n);

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }

    printf("Elements of array in sorted ascending order: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* ---------- 6. Insert in Unsorted Array ---------- */
void task6(void) {
    int n = read_size("Input the size of array : ");
    if (!n) return;
    int arr[n + 1], value, pos;
    printf("Input %d elements in the array in ascending order:\n", n);
    read_array(arr, n);

    printf("Input the value to be inserted : ");
    scanf("%d", &value);
    printf("Input the Position, where the value to be inserted :");
    scanf("%d", &pos);
    if (pos < 1 || pos > n + 1) {
        printf("Invalid position (must be between 1 and %d).\n", n + 1);
        return;
    }

    printf("The current list of the array : ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);

    for (int i = n; i >= pos; i--) arr[i] = arr[i - 1];
    arr[pos - 1] = value;
    n++;

    printf("\nAfter Insert the element the new list is : ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* ---------- 7. Circular Data Logger ---------- */
typedef struct {
    int data[BUFFER_SIZE];
    int head;    /* next write index */
    int count;   /* valid samples    */
} CircularLogger;

void logger_insert(CircularLogger *log, int value) {
    log->data[log->head] = value;
    log->head = (log->head + 1) % BUFFER_SIZE;
    if (log->count < BUFFER_SIZE) log->count++;
}

void logger_print(const CircularLogger *log) {
    if (log->count == 0) { printf("Buffer is empty.\n"); return; }
    int start = (log->count == BUFFER_SIZE) ? log->head : 0;
    printf("Samples (oldest -> newest): ");
    for (int i = 0; i < log->count; i++)
        printf("%d ", log->data[(start + i) % BUFFER_SIZE]);
    printf("\n");
}

void task7(void) {
    CircularLogger log = { {0}, 0, 0 };
    int choice, value;
    do {
        printf("\n  1. Insert sample\n  2. Print samples\n  0. Back\n  Choice: ");
        if (scanf("%d", &choice) != 1) return;
        if (choice == 1) {
            printf("  Enter sensor value: ");
            if (scanf("%d", &value) == 1) logger_insert(&log, value);
        } else if (choice == 2) {
            logger_print(&log);
        }
    } while (choice != 0);
}

/* ---------- 8. 2D Array Traversal ---------- */
void task8(void) {
    int matrix[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            matrix[i][j] = i * COLS + j + 1;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("matrix[%d][%d] = %2d   ", i, j, matrix[i][j]);
        printf("\n");
    }
}

/* ---------- Main menu ---------- */
int main(void) {
    void (*tasks[])(void) = { task1, task2, task3, task4, task5, task6, task7, task8 };
    int choice;
    do {
        printf("\n===== Arrays Assignment =====\n");
        printf("1. Array Reverse Display\n2. Array Sum Calculation\n3. Print Unique Elements\n");
        printf("4. Find Maximum & Minimum\n5. Sort Array Ascending\n6. Insert in Unsorted Array\n");
        printf("7. Circular Data Logger\n8. 2D Array Traversal\n0. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        if (choice >= 1 && choice <= 8) { printf("\n"); tasks[choice - 1](); }
        else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);
    return 0;
}
