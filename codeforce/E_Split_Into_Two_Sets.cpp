// https://codeforces.com/problemset/problem/1702/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
vector<LL> edge[N];
bool st[N];

bool check(){
    fill(st,st+1+n,0);
    for(int s=1;s<=n;s++){
        if(st[s]) continue;
        LL prev = 0, cur = s, c = 0;
        while(!st[cur]){
            st[cur] = 1;
            c++;
            LL nxt = edge[cur][0];
            if(nxt == prev) nxt = edge[cur][1];
            prev = cur;
            cur = nxt;
        }
        if(c%2==1) return false;
    }
    return true;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) edge[i].clear();
    bool ok = 1;

    for(int i=1;i<=n;i++){
        LL u,v;cin>>u>>v;
        if(u==v) ok = 0;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    for(int i=1;i<=n;i++){
        if(edge[i].size()!=2) ok = 0;
    }

    if(ok && check()) cout<<"YES\n";
    else cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}