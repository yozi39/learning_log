#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define lc (p<<1)
#define rc (p<<1|1)

const int N = 2e5+5;

LL n,q;
LL a[N],b[N],cnt[N];
struct node{
    int l,r;
    LL g;
}tr[N<<2];

void pushup(int p){
    tr[p].g=__gcd(tr[lc].g,tr[rc].g);
}

void build(int p,int l,int r){
    tr[p]={l,r,0};
    if(l==r){
        tr[p].g=b[l];
        return;
    }
    int mid=(l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void modify(int p,int x,LL v){
    int l=tr[p].l,r=tr[p].r;
    if(l==r){
        tr[p].g=v;
        return;
    }
    int mid=(l+r)>>1;
    if(x<=mid)modify(lc,x,v);
    else modify(rc,x,v);
    pushup(p);
}

LL query(){
    LL g=tr[1].g;
    return g==0?n:cnt[g];
}

void solve(){
    cin>>n>>q;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++)b[i]=(a[i]>a[i+1]?i:0);
    b[n]=0;

    build(1,1,n);
    cout<<query()<<'\n';

    for(int i=1;i<=q;i++){
        LL id,x;cin>>id>>x;
        a[id]=x;
        if(id>1)modify(1,id-1,a[id-1]>a[id]?id-1:0);
        if(id<n)modify(1,id,a[id]>a[id+1]?id:0);
        cout<<query()<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    for(int i=1;i<N;i++)
        for(int j=i;j<N;j+=i)cnt[j]++;

    int t;cin>>t;
    while(t--)solve();
}