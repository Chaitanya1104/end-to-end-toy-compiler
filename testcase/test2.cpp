int main(){
    int i=0;
    while(i<10){
        i++;
    }
    int a;
    for(a=0;a<10;a++){
        continue;
    }
    goto Label1;
    int c;
    c=10;
    Label1:
    int d;
    d=3;
    do{
        d--;
    }while(i>0); 
    return 0;
}