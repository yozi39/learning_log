#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m,w,x,y,z;
vector<int> edge[N];
int disx[N],disz[N];
LL dist[N];

struct node{
    int id;
    LL d;
    bool operator<(const node& b)const{
        return d>b.d;
    }
};

void bfs(int s,int d[]){
    fill(d+1,d+n+1,-1);
    queue<int> q;
    q.push(s);
    d[s] = 0;

    while(q.size()){
        int u = q.front();q.pop();
        for(auto v:edge[u]){
            if(d[v]!=-1)continue;
            d[v] = d[u]+1;
            q.push(v);
        }
    }
}

void dijkstra(){
    fill(dist+1,dist+n+1,LINF);
    priority_queue<node> heap;

    for(auto v:edge[w]){
        dist[v] = disx[v];
        heap.push({v,dist[v]});
    }

    while(heap.size()){
        auto u = heap.top();heap.pop();
        if(u.d!=dist[u.id])continue;

        for(auto v:edge[u.id]){
            if(dist[v]>u.d+3){
                dist[v] = u.d+3;
                heap.push({v,dist[v]});
            }
        }
    }
}

void solve(){
    cin>>n>>m;
    cin>>w>>x>>y>>z;
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<=m;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    bfs(x,disx);
    bfs(z,disz);

    LL ans = LINF;
    if(w==y)ans = disx[z];
    for(auto v:edge[w]){
        if(v==y){
            ans = min(ans,1LL*disx[y]+1+disz[w]);
        }
    }

    dijkstra();
    for(auto v:edge[y]){
        ans = min(ans,dist[v]+disz[v]+4);
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}