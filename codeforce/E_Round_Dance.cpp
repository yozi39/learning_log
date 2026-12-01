// https://codeforces.com/problemset/problem/1883/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,fa[N];
set<LL> edge[N];
bool ch[N];

LL find(int x){
    return fa[x] == x? x:fa[x] = find(fa[x]);
}

void un(LL x,LL y){
    fa[find(x)] = find(y);
}

void solve(){
    cin>>n;
    iota(fa+1,fa+1+n,1);
    for(int i=1;i<=n;i++){ edge[i].clear(); ch[i] = 0; }

    for(int i=1;i<=n;i++){
        int a;cin>>a;
        edge[i].insert(a);
        edge[a].insert(i);
        un(i,a);
    }

    for(int i=1;i<=n;i++)
        if(edge[i].size()==1) ch[find(i)] = 1;

    set<LL> mxn;
    for(int i=1;i<=n;i++) mxn.insert(find(i));

    LL ring = 0,line = 0;
    for(auto r:mxn){
        if(ch[r]) line++;
        else ring++;
    }

    cout<<ring+(line>0)<<' '<<mxn.size()<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}