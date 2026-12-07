#include<stdio.h>
#include<limits.h>
//爱与愁
int main(){
    int n,m;
    int now=0,min=INT_MAX;
    scanf("%d %d",&n,&m);
    int num[n];
    for(int i=0;i<n;i++){
        scanf("%d",&num[i]);
    }
    for(int i=0;i<n-m+1;i++){
        now=0;
        for(int j=0;j<m;j++){
            now += num[i+j];//num[i+j] debug 不然会一直让他不断的加上一个相同的数字
        }
        if(now<min){
            min=now;
        }
    }
    printf("%d",min);
}