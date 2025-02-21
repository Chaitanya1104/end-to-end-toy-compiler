

static void func(int a, int b){
    int c = a+b;
    return;
}

int main(){
    int a = 5;
    int b =0;
    for(int i=0; i<10; i++){
        a += b;
    }
    b+=5;
    double c=a*b; 

    switch (b+7)
    {
    case 0:
        /* code */
        b--;
        break;
    
    
    default:
        break;
    }

    int hi[5] = {0};
    char name[12] = "hello world";
    int *ptr = &b;
    int **hui = &ptr;
    ptr = *(hui+1);
    return 0;
} 