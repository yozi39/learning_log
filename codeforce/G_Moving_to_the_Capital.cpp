#include<bits/stdc++.h>
using namespace std;

typedef pair<int,int> PII;

const int N = 2e5+5,INF = 0x3f3f3f3f;

int n,m;
vector<int> edge[N];
vector<int> ret;
int f[N];

int dist[N];
bool st[N];
void dijkstra(){
    memset(dist,0x3f,sizeof dist);
    memset(st,0,sizeof st);
    priority_queue<PII,vector<PII>,greater<PII>> heap;
    heap.push({0,1});
    dist[1] = 0;
    
    while(heap.size()){
        auto x = heap.top().second;heap.pop();

        for(auto y:edge[x]){
            if(dist[y] > dist[x] + 1){
                dist[y] = dist[x] + 1;
                heap.push({dist[y],y});
            }
        }
    }
}

void solve(){
    cin>>n>>m;
    ret.clear();
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<=m;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
    }

    dijkstra();

    vector<int> ord;
    for(int i=1;i<=n;i++){
        f[i] = dist[i];
        ord.push_back(i);
    }

    sort(ord.begin(),ord.end(),[](int& x,int& y){
        return dist[x]>dist[y];
    });

    for(auto x:ord){
        for(auto y:edge[x]){
            if(dist[y]>dist[x]){
                f[x] = min(f[x],f[y]);
            } else {
                f[x] = min(f[x],dist[y]);
            }
        }
    }

    for(int i=1;i<=n;i++)cout<<f[i]<<' ';
    cout<<'\n';
}

int main(){
    int t;cin>>t;
    while (t--)solve();
}