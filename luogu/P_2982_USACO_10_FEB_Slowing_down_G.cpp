#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lowbit(x) (x&-x)

const LL N = 1e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,p[N];
vector<int> edge[N];
int dfn[N],idx,sz[N];
LL s[N];

void dfs(int x,int fa){
    dfn[x] = ++idx;
    sz[x] = 1;
    for(auto y:edge[x]){
        if(y == fa)continue;
        dfs(y,x);
        sz[x] += sz[y];
    }
}

void modify(int x,LL k){
    for(int i=x;i<=n;i+=lowbit(i))s[i]+=k;
}

LL query(int x){
    LL sum = 0;
    for(int i=x;i;i-=lowbit(i))sum+=s[i];
    return sum;
}

int main(){
    cin>>n;
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs(1,0);

    for(int i=1;i<=n;i++){
        int x;cin>>x;

        cout<<query(dfn[x])<<qp;
        int l = dfn[x],r = dfn[x]+sz[x]-1;
        modify(l,1);modify(r+1,-1);
    }
}