#include<bits/stdc++.h>
using namespace std;

const int N=110,M=1010;

int n,m,s,endd;
double x[N],y[N];

struct node{
    int a,b;
    double c;
}e[M];

double cal(int& a,int& b){
    double dx=x[a]-x[b],dy=y[a]-y[b];
    return sqrt(dx*dx+dy*dy);
}

double dist[N];
void bf(){
    for(int i=1;i<=n;i++)dist[i]=1e10;
    dist[s]=0;
    for(int i=1;i<n;i++){
        for(int j=1;j<=m;j++){
            int a=e[j].a,b=e[j].b;double w=e[j].c;

            if(dist[a]+w < dist[b]){
                dist[b]=dist[a]+w;
            }
            if(dist[b]+w < dist[a]){
                dist[a]=dist[b]+w;
            }
        }
    }
}

int main(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>x[i]>>y[i];
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>e[i].a>>e[i].b;
        e[i].c=cal(e[i].a,e[i].b);
    }
    cin>>s>>endd;

    bf();
    printf("%.2lf",dist[endd]);
}