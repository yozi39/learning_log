#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lowbit(x) (x&-x)

const LL N = 5e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,q;
vector<int> edge[N];
int t[N],v[N],x[N];
int dfn[N],sz[N],idx;
LL s[N];
LL ret[N];

void dfs(int x){
    dfn[x] = ++idx;
    sz[x] = 1;
    for(auto y:edge[x]){
        dfs(y);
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

void solve(){
    cin>>q;
    for(int i=1;i<=n;i++){
        edge[i].clear();
        dfn[i] = sz[i] = s[i] = 0;
    }
    idx = 0;n=1;

    for(int i=1;i<=q;i++){
        cin>>t[i]>>v[i];
        if(t[i] == 1){
            n++;
            edge[v[i]].push_back(n);
            x[i] = n;
        } else {
            cin>>x[i];
        }
    }

    dfs(1);

    t[0] = 1;x[0] = 1;
    for(int i=q;i>=0;i--){
        if(t[i] == 1)ret[x[i]] = query(dfn[x[i]]);
        else{
            int l = dfn[v[i]],r = dfn[v[i]]+sz[v[i]]-1;
            modify(l,x[i]);modify(r+1,-x[i]);
        }
    }

    for(int i=1;i<=n;i++)cout<<ret[i]<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}