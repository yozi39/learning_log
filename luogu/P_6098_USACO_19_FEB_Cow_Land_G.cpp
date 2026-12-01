#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lc p<<1
#define rc p<<1|1

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,q;
LL e[N];
vector<int> edge[N];
LL dfn[N],rnk[N],idx,dep[N],sz[N],fa[N],top[N],son[N];
struct node{
    int l,r;
    LL sum;
}tr[N<<2];

void dfs1(int x,int f){
    fa[x] = f;sz[x] = 1;dep[x] = dep[f] + 1;
    for(auto v:edge[x]){
        if(v == f)continue;
        dfs1(v,x);
        sz[x] += sz[v];
        if(sz[v]>sz[son[x]])son[x] = v;
    }
}

void dfs2(int x,int t){
    dfn[x] = ++idx;rnk[idx] = x;top[x] = t;
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y == fa[x] || y == son[x])continue;
        dfs2(y,y);
    }
}

void pushup(int p){
    tr[p].sum = tr[lc].sum^tr[rc].sum;
}

void build(int p,int l,int r){
    tr[p] = {l,r,e[rnk[l]]};
    if(l == r)return;

    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void modify(int p,int x,LL k){
    int l = tr[p].l,r = tr[p].r;
    if(x==l && x==r){
        tr[p].sum = k;
        return;
    }

    int mid = (l+r)>>1;
    if(x<=mid)modify(lc,x,k);
    else modify(rc,x,k);
    pushup(p);
}

LL query(int p,int x,int y){
    LL sum = 0;
    int l = tr[p].l,r = tr[p].r;

    if(x<=l && y>=r)return tr[p].sum;

    int mid = (l+r)>>1;
    if(x<=mid)sum ^= query(lc,x,y);
    if(y>mid)sum ^= query(rc,x,y);
    return sum;
}

LL query_path(int x,int y){
    LL sum = 0;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        sum ^= query(1,dfn[top[x]],dfn[x]);
        x = fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    sum ^= query(1,dfn[x],dfn[y]);
    return sum;
}

int main(){
    cin>>n>>q;
    for(int i=1;i<=n;i++)cin>>e[i];
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs1(1,0);
    dfs2(1,1);
    build(1,1,n);

    LL op,i,v;
    while(q--){
        cin>>op>>i>>v;
        if(op == 1){
            modify(1,dfn[i],v);
        } else {
            cout<<query_path(i,v)<<qp;
        }
    }
}