// https://codeforces.com/problemset/problem/1594/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
struct node{
    int l,r;
    string s;
}a[N];
vector<PLL> edge[N],in[N];

LL col[N],cnt[2];
bool ok;
void dfs(LL u){
    cnt[col[u]]++;
    for(auto& [v,k]:edge[u]){
        LL c=col[u]^k;

        if(col[v]==-1){
            col[v]=c;
            dfs(v);
        }else if(col[v]!=c){
            ok=0;
        }
    }
}

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        col[i]=-1;
        edge[i].clear();
    }

    for(int i=1;i<=m;i++){
        int u,v;cin>>u>>v;
        string ts;cin>>ts;
        LL k=(ts=="imposter");
        edge[u].push_back({v,k});
        edge[v].push_back({u,k});
    }

    LL ret=0;
    ok=1;

    for(int i=1;i<=n;i++){
        if(col[i]!=-1)continue;

        cnt[0]=cnt[1]=0;
        col[i]=0;
        dfs(i);

        ret+=max(cnt[0],cnt[1]);
    }

    cout<<(ok?ret:-1)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}