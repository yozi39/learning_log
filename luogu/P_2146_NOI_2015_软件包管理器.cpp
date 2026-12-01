#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'
#define lc p<<1
#define rc p<<1|1

const int N = 1e5 + 5;

int n,q;
vector<int> edge[N];
int dfn[N],idx,sz[N],dep[N],fa[N],top[N],son[N];
struct node{
    int l,r;
    int sum,tag;
}tr[N<<2];

void dfs1(int x,int f){
    fa[x] = f;dep[x] = dep[f]+1;sz[x] = 1;
    for(auto y:edge[x]){
        if(y == f)continue;
        dfs1(y,x);
        sz[x] += sz[y];
        if(sz[y] > sz[son[x]])son[x] = y;
    }
}

void dfs2(int x,int t){
    dfn[x] = ++idx;top[x] = t;
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y == fa[x] || y == son[x])continue;
        dfs2(y,y);
    }
}

void pushup(int p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
}

void build(int p,int l,int r){
    tr[p] = {l,r,0,-1};
    if(l == r)return;
    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
}

void lazy(int p,int k){
    tr[p].tag = k;
    tr[p].sum = k*(tr[p].r-tr[p].l+1);
}

void pushdown(int p){
    if(tr[p].tag != -1){
        lazy(lc,tr[p].tag);
        lazy(rc,tr[p].tag);
        tr[p].tag = -1;
    }
}

void modify(int p,int x,int y,int k){
    int l = tr[p].l,r = tr[p].r;
    if(x<=l && y>=r){
        lazy(p,k);
        return;
    }
    pushdown(p);
    int mid = (l+r)>>1;
    if(x<=mid)modify(lc,x,y,k);
    if(y>mid)modify(rc,x,y,k);
    pushup(p);
}

void modify_path(int x){
    while(top[x] != 1){
        modify(1,dfn[top[x]],dfn[x],1);
        x = fa[top[x]];
    }
    modify(1,dfn[1],dfn[x],1);
}

void modify_tree(int x){
    modify(1,dfn[x],dfn[x]+sz[x]-1,0);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=2;i<=n;i++){
        int x;cin>>x;x++;
        edge[x].push_back(i);
        edge[i].push_back(x);
    }

    dfs1(1,0);
    dfs2(1,1);
    build(1,1,n);

    cin>>q;
    while(q--){
        string op;int x;cin>>op>>x;x++;
        int before = tr[1].sum;
        if(op == "install")modify_path(x);
        else modify_tree(x);
        cout<<abs(tr[1].sum-before)<<qp;
    }
}