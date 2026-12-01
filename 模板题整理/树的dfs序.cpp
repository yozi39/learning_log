// https://loj.ac/p/144
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lowbit(x) (x&-x)
const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m,r,a[N];
vector<int> edge[N];
int dfn[N],sz[N],idx;
LL s[N];

void modify(int x,int k){
    for(int i=x;i<=n;i+=lowbit(i))s[i]+=k;
}

LL query(int x){
    LL sum = 0;
    for(int i=x;i;i-=lowbit(i))sum+=s[i];
    return sum;
}

void dfs(int x,int fa){
    dfn[x] = ++idx;
    sz[x] = 1;

    modify(dfn[x],a[x]);//初始的权值
    for(auto y:edge[x]){
        if(y == fa)continue;
        dfs(y,x);
        sz[x] += sz[y];
    }
}

int main(){
    cin>>n>>m>>r;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }
    
    dfs(r,0);

    while(m--){
        int op,a,x;cin>>op>>a;
        if(op == 1){
            cin>>x;
            modify(dfn[a],x);
        } else {
            int l = dfn[a],r = dfn[a]+sz[a]-1;
            cout<<query(r)-query(l-1)<<qp;
        }
    }
}