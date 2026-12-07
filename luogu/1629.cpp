#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
const int N=1e3+10;
int n,m;
vector<PII> edge[N],redge[N];

int dist[N],st[N];
priority_queue<PII,vector<PII>,greater<PII>> q;
void dijkktra(){
    memset(dist,0x3f,sizeof dist);
    dist[1]=0;
    q.push({0,1});

    while (q.size())
    {
        auto x=q.top();q.pop();
        int a=x.first,b=x.second;
        
        if(st[b])continue;
        st[b]=true;

        for(auto& y:edge[b]){
            if(dist[y.first] > dist[b]+y.second){
                dist[y.first]=dist[b]+y.second;
                q.push({dist[y.first],y.first});
            }
        }
    }
}


void re(){
    memset(dist,0x3f,sizeof dist);
    memset(st,0,sizeof st);
    dist[1]=0;
    q.push({0,1});

    while (q.size())
    {
        auto x=q.top();q.pop();
        int a=x.first,b=x.second;
        
        if(st[b])continue;
        st[b]=true;

        for(auto& y:redge[b]){
            if(dist[y.first] > dist[b]+y.second){
                dist[y.first]=dist[b]+y.second;
                q.push({dist[y.first],y.first});
            }
        }
    }
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int a,b,c;cin>>a>>b>>c;
        edge[a].push_back({b,c});
        redge[b].push_back({a,c});
    }

    dijkktra();

    long long ans=0;
    for(int i=1;i<=n;i++){
        ans+=dist[i];
    }
    re();
    for(int i=1;i<=n;i++){
        ans+=dist[i];
    }
    cout<<ans;
}