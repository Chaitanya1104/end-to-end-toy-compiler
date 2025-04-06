// // Function prototypes
// int add(int a, int b);
// void printInfo(char name[], int age);
// float calculateAverage(float num1, float num2, float num3);

// int main() {
//     int x, y, sum;
//     char name[50]
//     int age;
//     flot num1, num2, num3, average

//     // scanf example
//     printf("Enter two integers: ");
//     scanf("%d %d", &x, &y);

//     // Function call with arguments
//     sum = add(x, y);

//     // printf example
//     printf("The sum of %d and %d is %d\n", x, y, sum);

//     // More scanf and printf examples
//     printf("Enter your name: ");
//     scanf("%s", name);
//     printf("Enter your age: ");
//     scanf("%d", &age);

//     // Function call with array and int arguments
//     printInfo(name, age);

//     // scanf with multiple float inputs
//     printf("Enter three float numbers: ");
//     scanf("%f %f %f", &num1, &num2, &num3);

//     // Function call with multiple float arguments
//     average = calculateAverage(num1, num2, num3);

//     // printf with float formatting
//     printf("The average of %.2f, %.2f, and %.2f is %.2f\n", num1, num2, num3, average);

//     return 0
// }

// // Function definitions
// int add(int a, int b) {
//     return a + b;
// }

// void printInfo(char name[], int age) {
//     printf("Name: %s, Age: %d\n", name, age);
// }

// float calculateAverage(float num1, float num2, float num3) {
//     return (num1 + num2 + num3) / 3.0;
// }

// Function prototypes
// int add(int a, int b);
// void printInfo(char name[], int age);
// float calculateAverage(float num1, float num2, float num3);

// Function definitions
int add(int a, int b) {
    return a + b;
}

void printInfo(char name[], int age) {
    // printf("Name: %s, Age: %d\n", name, age);
}

float calculateAverage(float num1, float num2, float num3) {
    return (num1 + num2 + num3) / 3.0;
}

int main() {
    int x, y, sum;
    char name[50];
    int age;
    float num1, num2, num3, average;

    // scanf example
    // printf("Enter two integers: ");
    // scanf("%d %d", x, y);

    // Function call with arguments
    sum = add(x, y);

    // printf example
    // printf("The sum of %d and %d is %d\n", x, y, sum);

    // More scanf and printf examples
    // printf("Enter your name: ");
    // scanf("%49s", name); // Limits input to avoid buffer overflow
    // printf("Enter your age: ");
    // scanf("%d", age);

    // Function call with array and int arguments
    printInfo(name, age);

    // scanf with multiple float inputs
    // printf("Enter three float numbers: ");
    // scanf("%f %f %f", num1, num2, num3);

    // Function call with multiple float arguments
    average = calculateAverage(num1, num2, num3);

    // printf with float formatting
    // printf("The average of %.2f, %.2f, and %.2f is %.2f\n", num1, num2, num3, average);

    return 0; // Missing semicolon fixed
}


