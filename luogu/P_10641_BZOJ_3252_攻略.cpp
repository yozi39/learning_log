// https://www.luogu.com.cn/problem/P10641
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
LL w[N];
vector<LL> edge[N];
LL top[N],len[N],son[N],tmp[N],m;

void dfs1(int x){
    for(auto y:edge[x]){
        dfs1(y);
        if(len[y] > len[son[x]]) son[x] = y;
    }
    len[x] = len[son[x]] + w[x];
}

void dfs2(int x,int t){
    top[x] = t;
    if(top[x] == x)tmp[++m] = len[x];
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y == son[x])continue;
        dfs2(y,y);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>w[i];
    for(int i=1;i<n;i++){
        LL u,v;cin>>u>>v;
        edge[u].push_back(v);
    }

    dfs1(1);
    dfs2(1,1);

    sort(tmp+1,tmp+1+m,greater<LL>());

    LL ret = 0;
    for(int i=1;i<=min(k,n);i++)ret+=tmp[i];
    cout<<ret;
}