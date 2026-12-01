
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
LL w[N];
vector<int> edge[N];
LL dfn[N],rnk[N],sz[N],dep[N],fa[N],son[N],top[N],idx;

struct node{
    int l,r;
    LL sum,mx;
}tr[N<<2];

void dfs1(int x,int f){
    fa[x]=f;sz[x]=1;dep[x]=dep[f]+1;
    for(auto y:edge[x]){
        if(y==f)continue;
        dfs1(y,x);
        sz[x]+=sz[y];
        if(sz[y]>sz[son[x]])son[x]=y;
    }
}

void dfs2(int x,int t){
    top[x]=t;dfn[x]=++idx;rnk[idx]=x;
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y==fa[x] || y==son[x])continue;
        dfs2(y,y);
    }
}

void pushup(int p){
    tr[p].sum=tr[lc].sum+tr[rc].sum;
    tr[p].mx=max(tr[lc].mx,tr[rc].mx);
}

void build(int p,int l,int r){
    tr[p]={l,r,0,0};
    if(l==r){
        tr[p].sum=tr[p].mx=w[rnk[l]];
        return;
    }
    int mid=(l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void modify(int p,int x,LL k){
    int l=tr[p].l,r=tr[p].r;
    if(l==r){
        tr[p].sum=tr[p].mx=k;
        return;
    }
    int mid=(l+r)>>1;
    if(x<=mid)modify(lc,x,k);
    else modify(rc,x,k);
    pushup(p);
}

LL query_sum(int p,int x,int y){
    int l=tr[p].l,r=tr[p].r;
    if(x<=l && r<=y)return tr[p].sum;
    int mid=(l+r)>>1;
    LL sum=0;
    if(x<=mid)sum+=query_sum(lc,x,y);
    if(y>mid)sum+=query_sum(rc,x,y);
    return sum;
}

LL query_max(int p,int x,int y){
    int l=tr[p].l,r=tr[p].r;
    if(x<=l && r<=y)return tr[p].mx;
    int mid=(l+r)>>1;
    LL mx=-LINF;
    if(x<=mid)mx=max(mx,query_max(lc,x,y));
    if(y>mid)mx=max(mx,query_max(rc,x,y));
    return mx;
}

LL query_sum(int x,int y){
    LL sum=0;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        sum+=query_sum(1,dfn[top[x]],dfn[x]);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    sum+=query_sum(1,dfn[x],dfn[y]);
    return sum;
}

LL query_max(int x,int y){
    LL mx=-LINF;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        mx=max(mx,query_max(1,dfn[top[x]],dfn[x]));
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    mx=max(mx,query_max(1,dfn[x],dfn[y]));
    return mx;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }
    for(int i=1;i<=n;i++)cin>>w[i];

    dfs1(1,0);
    dfs2(1,1);
    build(1,1,n);

    cin>>m;
    while(m--){
        string s;
        int x,y;
        cin>>s>>x>>y;
        if(s=="CHANGE"){
            modify(1,dfn[x],y);
        }else if(s=="QMAX"){
            cout<<query_max(x,y)<<qp;
        }else{
            cout<<query_sum(x,y)<<qp;
        }
    }
}
