// Structure definition
int hil;
struct Person {
    char name[50];
    int age;
    float height;
};

int h;


int main() {
    // Integer array
    int numbers[MAX_SIZE] = {10, 20, 30, 40, 50};
    
    // Character array (string)
    char greeting[] = "Hello, World!";   
    
    // Pointer to integer
    int *ptr = numbers;
    
    // Structure
    struct Person person1;
    strcpy(person1.name, "John Doe");
    person1.age = 30;
    person1.height = 1.75;
    
    // Pointer to structure
    struct Person *personPtr = &person1;
    
    // Using integer array
    printf("Integer Array: ");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    
    // Using character array
    printf("Character Array: %s\n", greeting);
    
    // Using pointer to access array
    printf("First element using pointer: %d\n", *ptr);
    printf("Second element using pointer: %d\n", *(ptr + 1));
    
    
    // Accessing structure members
    printf("Person: %s, Age: %d, Height: %.2f\n", 
           person1.name, person1.age, person1.height);
    
    // Accessing structure members using pointer
    printf("Person (using pointer): %s, Age: %d, Height: %.2f\n", 
           personPtr->name, personPtr->age, personPtr->height);
    
    return 0;
}

// Function definition
void printArray(int *arr, int size) {
    printf("Array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}
int a;