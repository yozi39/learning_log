#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;

int n,q;
int fa[N],siz[N];
int ans[N];
struct video{
    int p,q,r;

    bool operator<(const video& other) const {
        return r>other.r;
    }
}a[N];
struct question
{
    int k,v,id;

    bool operator<(const question& other) const {
        return k>other.k;
    }
}b[N];

int find(int x){
    return fa[x]==x? x:fa[x]=find(fa[x]);
}

void un(int x,int y){
    int fx=find(x),fy=find(y);
    if(fx==fy) return;

    fa[fx]=fy;
    siz[fy]+=siz[fx];
}

int lastpos=1;

void kruskal(int k){
    while(lastpos<n && a[lastpos].r>=k){
        un(a[lastpos].p,a[lastpos].q);
        lastpos++;
    }
}

int main(){
    cin>>n>>q;
    for(int i=1;i<n;i++)cin>>a[i].p>>a[i].q>>a[i].r;
    for(int i=1;i<=q;i++){
        cin>>b[i].k>>b[i].v;
        b[i].id=i;
    }
    for(int i=1;i<=n;i++){
        fa[i]=i;
        siz[i]=1;
    }

    sort(b+1,b+1+q);
    sort(a+1,a+n);

    for(int i=1;i<=q;i++){
        int pos=b[i].k;
        int value=b[i].v;
        int id=b[i].id;

        kruskal(pos);

        ans[id]=siz[find(value)]-1;
    }

    for(int i=1;i<=q;i++){
        cout<<ans[i]<<'\n';
    }
}