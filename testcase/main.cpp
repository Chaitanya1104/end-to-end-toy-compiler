int main(){
    int a = 5;
    int b =0;
    if(a==5){
        a+=1;
    }
    if(a>b){
        a+=b;
    }
    else {
        b+=a;
    }

    for(b=0; b<10; b++){
        a += b;
    }
    b+=5;
    for(a=0; a<10; a++){
        b += a;
    }
    
    do{
        a--;
    }while(a>0);
    return 0;
}