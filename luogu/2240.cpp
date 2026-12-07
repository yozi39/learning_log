#include<bits/stdc++.h>
#include<cstdio>
using namespace std;

struct P2240
{
    int m,v;
}q[10000];

bool cmp(P2240 a,P2240 b){
    return (a.v*b.m)>(b.v*a.m);
}

int main(){
    int N,T;
    cin>>N>>T;
    for(int i=1;i<=N;i++){
        cin>>q[i].m>>q[i].v;
    }
    sort(q+1,q+1+N,cmp);
    int i=1;
    double ans=0;
    while(i <= N && T > 0){
        if(T>=q[i].m){
            ans+=q[i].v;
            T-=q[i].m;
            i++;
        }
        else {
            ans+=1.0*T*q[i].v/q[i].m;
            break;
        }
    }
    printf("%.2lf",ans);
}