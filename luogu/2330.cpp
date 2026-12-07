#include<bits/stdc++.h>
using namespace std;

const int N=8010;
int n,m,fa[N];
struct P2330
{
    int x,y,k;
}a[N];

int find(int x){
    return fa[x]==x ? x:fa[x]=find(fa[x]);
}

bool cmp(P2330& a,P2330& b){
    return a.k<b.k;
}

int kruskal(){
    sort(a+1,1+a+m,cmp);
    int ret=0;
    for(int i=1;i<=m;i++){
        int x=a[i].x,y=a[i].y,z=a[i].k;
        int fx=find(x),fy=find(y);

        if(fx!=fy){
            ret=max(ret,z);
            fa[fx]=fy;
        }
    }
    return ret;
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>a[i].x>>a[i].y>>a[i].k;
        fa[i]=i;
    }

    cout<<n-1<<' ';
    int ans=kruskal();
    cout<<ans;
}