typedef int arr[4];
typedef int* IntPtr;
typedef struct struct_type {
    int x;
    int y;
} Alias;
typedef char ch;
int*& z;
int & z=a;
int add(int a, int b) {
    return a + b;
}

static int x = 10;
int main() {
    int i, j, choice;
    
    int (*fptr)(int, int);
    fptr = &add;
    
    // For loop
    printf("For loop:\n")
    for (i = 0; i < 5; i++) {
        printf("%d ", i);
    }
    printf("\n\n");
    
    // While loop
    printf("While loop:\n");
    i = 0;
    while (i < 5) {
        printf("%d ", i);
        i++;
    }
    printf("\n\n"
    
    // Do-while loop
    printf("Do-while loop:\n");
    i = 0;
    do {
        printf("%d ", i);
        i++;
    } while (i < 5);
    printf("\n\n");
    
    // Nested loops
    printf("Nested loops:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("(%d,%d) ", i, j);
        }
        printf("\n");
    }
    printf("\n");
    
    // Switch case
    printf("Enter a number between 1 and 3: ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            printf("You chose one\n");
            break;
        case 2:
            printf("You chose two\n");
            break;
        case 3
            printf("You chose three\n");
            brek;
        default:
            printf("Invalid choice\n");
    }
    
    return 0;
}