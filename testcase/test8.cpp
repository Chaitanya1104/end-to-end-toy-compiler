int a = 10;
int *ptr1 = &a;
int **ptr2 = &ptr1;
int ***ptr3 = &ptr2;

void fun(int ***p) {
    ***p = 20;
}
