#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
//图论动态规划
const int N=1e6+10,MOD=100003,INF=0x3f3f3f3f;

int n,m;
vector<int> edge[N];
int f[N];

int dist[N];
void bfs(){
    queue<int> q;
    memset(dist,0x3f,sizeof dist);
    q.push(1);
    f[1]=1;
    dist[1]=0;

    while(q.size()){
        auto x=q.front();q.pop();
        for(auto& y:edge[x]){
            if(dist[y]==dist[x]+1){
                f[y]=(f[x]+f[y])%MOD;
            }
            else if(dist[y] > dist[x]+1){
                dist[y]=dist[x]+1;
                f[y]=f[x];
                q.push(y);
            }
        }
    }
}

int st[N],cnt[N];
priority_queue<PII,vector<PII>,greater<PII>> heap;
void dijkstra();

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int a,b;scanf("%d%d",&a,&b);
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    // bfs();
    dijkstra();

    for(int i=1;i<=n;i++){
        printf("%d\n",cnt[i]);
    }
}

void dijkstra(){
    memset(dist,0x3f,sizeof dist);
    heap.push({0,1});
    dist[1]=0;
    cnt[1]=1;

    while(heap.size()){
        auto t=heap.top();heap.pop();
        auto a=t.second;

        if(st[a])continue;
        st[a]=true;

        for(auto& y:edge[a]){
            if(dist[y] == dist[a]+1){
                cnt[y]=(cnt[a]+cnt[y])%MOD;
            }
            else if(dist[y] > dist[a]+1){
                dist[y]=dist[a]+1;
                cnt[y]=cnt[a];
                heap.push({dist[y],y});
            }
        }
    }
}