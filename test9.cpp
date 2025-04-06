// int factorial(int n) {
//     if (n == 0)
//         return 1;
//     return n * factorial(n - 1);  // Recursive call
// }

void func(int a){
    a = a + 1;
}

 int main() {
    int num = 5;
    // int result = factorial(num);
    //printf("Factorial of %d is %d\n", num, result);
    int i = 0;
    until(i == 5){
        // printf("%d\n", i);
        func(i);
        i++;
    }

    return 0;
 }