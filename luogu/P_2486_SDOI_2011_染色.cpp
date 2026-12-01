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

int n,m;
int c[N];
vector<int> edge[N];
LL dfn[N],rnk[N],idx,sz[N],dep[N],fa[N],top[N],son[N];
struct node{
    int l,r;
    LL c,tag;
    LL leftc,rightc,num;
}tr[N<<2];

void dfs1(int x,int f){
    fa[x] = f;dep[x] = dep[f]+1;sz[x] = 1;
    for(auto y:edge[x]){
        if(y == f)continue;
        dfs1(y,x);
        sz[x] += sz[y];
        if(sz[y]>sz[son[x]])son[x] = y;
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
    tr[p].leftc = tr[lc].leftc;
    tr[p].rightc = tr[rc].rightc;
    tr[p].num = tr[lc].num+tr[rc].num+(tr[lc].rightc==tr[rc].leftc? -1:0);
}

void build(int p,int l,int r){
    tr[p] = {l,r,c[rnk[l]],-1,c[rnk[l]],c[rnk[l]],1};
    if(l == r)return;

    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void lazy(int p,LL k){
    tr[p].num = 1;
    tr[p].leftc = k;
    tr[p].rightc = k;
    tr[p].tag = k;
}

void pushdown(int p){
    if(tr[p].tag != -1){
        lazy(lc,tr[p].tag);
        lazy(rc,tr[p].tag);
        tr[p].tag = -1;
    }
}

void modify(int p,int x,int y,LL k){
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

LL query(int p,int x,int y){
    int l = tr[p].l,r = tr[p].r;
    if(x<=l && y>=r){
        return tr[p].num;
    }

    pushdown(p);
    LL sum = 0;int mid = (l+r)>>1;
    if(x<=mid)sum+=query(lc,x,y);
    if(y>mid)sum+=query(rc,x,y);
    if(x<=mid && y>mid && tr[lc].rightc==tr[rc].leftc)sum--;   // 两边都查了，拼接处同色就少算一段
    return sum;
}

void modify_path(int x,int y,LL k){
    while(top[x] != top[y]){
        if(dep[top[x]] < dep[top[y]])swap(x,y);
        modify(1,dfn[top[x]],dfn[x],k);
        x = fa[top[x]];
    }
    if(dep[x] > dep[y])swap(x,y);
    modify(1,dfn[x],dfn[y],k);
}

LL getc(int p,int x){
    int l = tr[p].l,r = tr[p].r;
    if(l == r)return tr[p].leftc;
    pushdown(p);
    int mid = (l+r)>>1;
    if(x<=mid)return getc(lc,x);
    return getc(rc,x);
}

LL query_path(int x,int y){
    LL sum = 0;
    while(top[x] != top[y]){
        if(dep[top[x]] < dep[top[y]])swap(x,y);
        sum += query(1,dfn[top[x]],dfn[x]);
        if(getc(1,dfn[top[x]]) == getc(1,dfn[fa[top[x]]]))sum--;
        x = fa[top[x]];
    }
    if(dep[x] > dep[y])swap(x,y);
    sum += query(1,dfn[x],dfn[y]);
    return sum;
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>c[i];
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs1(1,0);
    dfs2(1,1);
    build(1,1,n);

    while(m--){
        char op;int a,b,c;cin>>op>>a>>b;
        if(op == 'Q'){
            cout<<query_path(a,b)<<qp;
        } else {
            cin>>c;
            modify_path(a,b,c);
        }
    }
}