int factorial(int n) {
    if (n == 0)
        return 1;
    return n * factorial(n - 1);  // Recursive call
}

int main() {
    int num = 5;
    int result = factorial(num);
    int i = 0;
    until (i == 5) {
        printf("%d\n", i);
        int hijima = 0;
        i++;
    }
    printf("Factorial of %d is %d\n", num, result);
    return 0;
}
