// https://codeforces.com/problemset/problem/1946/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
vector<int> edge[N];

LL fa[N],sz[N],cnt;
void dfs(int x,int f,LL max){
    sz[x] = 1;fa[x] = f;
    for(auto y:edge[x]){
        if(y == f)continue;
        dfs(y,x,max);
        if(sz[y]>=max){cnt++;continue;}
        sz[x] += sz[y];
    }
}

bool check(LL x){
    cnt = 0;
    dfs(1,0,x);
    if(sz[1]>=x) cnt++;
    return cnt>k;
}

void solve(){
    for(int i=1;i<=n;i++) edge[i].clear();
    cin>>n>>k;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    LL l = 1,r=n;
    while(l<r){
        int mid = (l+r+1)/2;
        if(check(mid))l = mid;
        else r = mid-1;
    }
    cout<<l<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}