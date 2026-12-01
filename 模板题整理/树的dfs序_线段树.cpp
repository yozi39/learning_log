#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lc p<<1
#define rc p<<1|1

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m,r,a[N];
vector<int> edge[N];
int dfn[N],sz[N],idx,rnk[N];
struct node{
    int l,r;
    LL sum,add;
}tr[N<<2];

void dfs(int x,int fa){
    sz[x] = 1;dfn[x] = ++idx;rnk[idx] = x;
    for(auto y:edge[x]){
        if(y == fa)continue;
        dfs(y,x);
        sz[x] += sz[y];
    }
}

void pushup(int p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
}

void build(int p,int l,int r){
    tr[p] = {l,r,a[rnk[l]],0};
    if(l == r)return;
    
    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void lazy(int p,LL k){
    tr[p].sum += (tr[p].r-tr[p].l+1)*k;
    tr[p].add += k;
}

void pushdown(int p){
    if(tr[p].add){
        lazy(lc,tr[p].add);
        lazy(rc,tr[p].add);
        tr[p].add = 0;
    }
}

void modify(int p,int x,int y,LL k){
    int l = tr[p].l,r=tr[p].r;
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
    if(x<=l && r<=y){
        return tr[p].sum;
    }

    pushdown(p);
    LL ret = 0;
    int mid = (l+r)>>1;
    if(x<=mid)ret += query(lc,x,y);
    if(y>mid)ret += query(rc,x,y);
    return ret;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin>>n>>m>>r;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs(r,0);
    build(1,1,n);

    while(m--){
        int op,a,x;cin>>op>>a;
        int l = dfn[a],r=dfn[a]+sz[a]-1;
        if(op == 1){
            cin>>x;
            modify(1,l,r,x);
        } else {
            cout<<query(1,l,r)<<qp;
        }
    }
}