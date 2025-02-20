struct Person {
  int age;
  char name[20];
};

void func(int a,int b){
    a+=b;
}


int main(){
    struct Person p1 = { 20,"ALice"};
    int a=5;
    func(a,5);
    printf("%d",a);
    return 0;
}