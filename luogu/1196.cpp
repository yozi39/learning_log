#include<bits/stdc++.h>
using namespace std;

const int N=3e4+10;

int n,fa[N],d[N],siz[N];
vector<int> ret;

int find(int x){
    if(fa[x]==x)return x;

    int t=find(fa[x]);
    d[x]+=d[fa[x]];
    return fa[x]=t;
}

void merge(int x,int y){
    int fx=find(x),fy=find(y);
    if(fx!=fy){
        int t=siz[fx];
        siz[fx]=0;
        fa[fx]=fy;
        d[fx]=siz[fy];
        siz[fy]+=t;
    }
}

int check(int x,int y){
    int fx=find(x),fy=find(y);
    if(fx==fy){
        return abs(d[x]-d[y])-1;
    }
    else{
        return -1;
    }
}

int main(){
    cin>>n;
    for(int i=1;i<N;i++){
        fa[i]=i;
        siz[i]=1;
    }

    while(n--){
        char op;
        int x,y;cin>>op>>x>>y;
        if(op=='M'){
            merge(x,y);
        }
        else{
            ret.push_back(check(x,y));
        }
    }

    for(auto v:ret)cout<<v<<'\n';
}