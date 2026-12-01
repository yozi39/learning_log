// https://codeforces.com/problemset/problem/1805/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,l,r;
vector<LL> edge[N];
LL d[N],rd[N];
LL ret[N],pret[N];

void dfs1(int x,int fa){
    for(auto v:edge[x]){
        if(v==fa)continue;
        d[v] = d[x]+1;
        if(d[v]>d[l]) l=v;
        dfs1(v,x);
    }
}

void dfs2(int x,int fa){
    for(auto v:edge[x]){
        if(v == fa)continue;
        d[v] = d[x] + 1;
        if(d[v] > d[r])r = v;
        dfs2(v,x);
    }
}

void dfs3(int x,int fa){
    for(auto v:edge[x]){
        if(v == fa)continue;
        rd[v] = rd[x] + 1;
        dfs3(v,x);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    dfs1(1,0);
    d[l] = 0;
    dfs2(l,0);
    dfs3(r,0);

    for(int i=1;i<=n;i++){
        ret[max(d[i],rd[i])]++;
    }

    pret[0] = 0;
    for(int i=1;i<=n;i++){
        pret[i] = ret[i] + pret[i-1];
    }

    LL D = d[r];
    for(int k=1;k<=n;k++){
        if(k>D) cout<<n<<' ';
        else cout<<1+pret[k-1]<<' ';
    }
}