// https://codeforces.com/problemset/problem/1856/E1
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
vector<int> edge[N];
LL fa[N],sz[N];
bool dp[N];

void init(int x,int f){
    sz[x] = 1;fa[x] = f;
    for(auto y:edge[x]){
        if(y == f)continue;
        init(y,x);
        sz[x] += sz[y];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin>>n;
    for(int i=2;i<=n;i++){
        int x;cin>>x;
        edge[i].push_back(x);
        edge[x].push_back(i);
    }

    init(1,0);

    LL ret = 0;
    for(int v=1;v<=n;v++){
        int S = sz[v]-1;
        for(int s=0;s<=S;s++) dp[s] = 0;
        dp[0] = 1;
        for(auto y:edge[v]){
            if(y == fa[v])continue; 
            for(int s=S; s>=sz[y]; s--)
                dp[s] |= dp[s-sz[y]];
        }
        int s = S/2;
        while(!dp[s]) s--;
        ret += 1LL*s*(S-s);
    }

    cout<<ret<<'\n';
}