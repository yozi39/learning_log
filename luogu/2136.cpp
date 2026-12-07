#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
const int N=1e3+10,INF=0x3f3f3f3f;

int n,m;
vector<PII> edge[N];


int dist[N],st[N],cnt[N];
bool spfa(){
    memset(dist,0x3f,sizeof dist);
    for(int i=1;i<=n;i++){
        cnt[i]=0;
        st[i]=false;
    }
    queue<int> q;
    dist[1]=0;
    q.push(1);
    st[1]=true;

    while(q.size()){
        int a=q.front();q.pop();
        st[a]=false;
        for(auto& y:edge[a]){
            int b=y.first,c=y.second;
            if(dist[b] > dist[a]+c){
                dist[b]=dist[a]+c;
                cnt[b]=cnt[a]+1;
                if(cnt[b] >=n)return true;
                if(!st[b]){
                    q.push(b);
                    st[b]=true;
                }
            }
        }
    }
    return false;
}

bool spfaa(){
    memset(dist,0x3f,sizeof dist);
    for(int i=1;i<=n;i++){
        cnt[i]=0;
        st[i]=false;
    }
    queue<int> q;
    dist[n]=0;
    q.push(n);
    st[n]=true;

    while(q.size()){
        int a=q.front();q.pop();
        st[a]=false;
        for(auto& y:edge[a]){
            int b=y.first,c=y.second;
            if(dist[b] > dist[a]+c){
                dist[b]=dist[a]+c;
                cnt[b]=cnt[a]+1;
                if(cnt[b] >=n)return true;
                if(!st[b]){
                    q.push(b);
                    st[b]=true;
                }
            }
        }
    }
    return false;
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int a,b,c;cin>>a>>b>>c;
        edge[a].push_back({b,-c});
    }

    int ans;
    bool flag=false;
    flag=spfa();
    ans=dist[n];

    if(flag || spfaa())cout<<"Forever love";
    else{
        cout<<min(ans,dist[1]);
    }
}