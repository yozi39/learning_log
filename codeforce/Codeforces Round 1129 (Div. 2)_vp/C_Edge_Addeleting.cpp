#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 5e5+5;

int n,m,dist[N],ret;
vector<int> edge[N];

void bfs(){
    fill(dist+1,dist+n+1,-1);
    queue<int> q;
    q.push(n);
    dist[n] = 0;
    ret = 0;

    while(q.size()){
        int x = q.front();q.pop();
        for(int y:edge[x]){
            if(y==1){
                ret = dist[x]+1;
                continue;
            }
            if(dist[y]!=-1)continue;
            dist[y] = dist[x]+1;
            q.push(y);
        }
    }
}

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)edge[i].clear();

    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    bfs();

    for(int i=1;i<=m;i++){
        int v;cin>>v;
        if(dist[v]!=-1){
            ret = max(ret,dist[v]+1);
        }
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}