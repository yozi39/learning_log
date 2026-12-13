#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
const int N= 2e5+5;

LL n,m,k;
set<LL> busy;
vector<LL> edge[N];

bool st[N];
vector<LL> ans[N],order;
void dfs(LL s){
    for(auto v:edge[s]){
        if(st[v])continue;
        st[v]=1;
        ans[s].push_back(v);
    }

    if(ans[s].empty())return;
    order.push_back(s);

    for(auto v:ans[s]){
        dfs(v);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m>>k;
    for(int i=1;i<=k;i++){
        LL x;cin>>x;
        busy.insert(x);
    }
    for(int i=1;i<=m;i++){
        LL u,v;cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    for(auto v:busy){
        edge[v].clear();
    }

    for(int i=1;i<=n;i++){
        if(busy.count(i))continue;
        st[i]=1;
        dfs(i);
        break;
    }

    for(int i=1;i<=n;i++){
        if(!st[i]){
            cout<<"No";
            return 0;
        }
    }

    cout<<"Yes\n";
    cout<<order.size()<<'\n';
    for(auto x:order){
        cout<<x<<' '<<ans[x].size()<<' ';
        for(auto y:ans[x]){
            cout<<y<<' ';
        }
        cout<<'\n';
    }
}