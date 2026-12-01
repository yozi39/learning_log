// https://codeforces.com/problemset/problem/1915/g
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1000 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
LL s[N];
vector<PLL> edge[N];
LL dp[N][N];
struct node{
    LL t,c,b;
    bool operator<(const node& other) const {
        return t>other.t;
    }
};

bool st[N][N];
void dijkstra(){
    memset(dp,0x3f,sizeof dp);
    memset(st,0,sizeof st);
    priority_queue<node> heap;
    heap.push({0,1,1});
    dp[1][1] = 0;

    while(heap.size()){
        auto t = heap.top();heap.pop();
        if(st[t.c][t.b])continue;
        st[t.c][t.b] = 1;

        for(auto [v,w]:edge[t.c]){
            LL nb = (s[v] < s[t.b] ? v : t.b);
            if(dp[t.c][t.b]+s[t.b]*w < dp[v][nb]){
                dp[v][nb] = dp[t.c][t.b]+s[t.b]*w;
                heap.push({dp[v][nb],v,nb});
            }
        }
    }
}

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<=m;i++){
        LL u,v,w;cin>>u>>v>>w;
        edge[u].push_back({v,w});
        edge[v].push_back({u,w});
    }
    for(int i=1;i<=n;i++)cin>>s[i];

    dijkstra();
    
    LL ret = LINF;
    for(int i=1;i<=n;i++){
        ret = min(ret,dp[n][i]);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}