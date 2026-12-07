#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
const int N=2e3+10,INF=0x3f3f3f3f;

int n,m;
vector<PII> edge[N];

int dist[N],st[N],cnt[N];
bool spfa(){
    queue<int> q;
    q.push(1);
    dist[1]=0;
    st[1]=true;
    cnt[1]=0;

    while(q.size()){
        int x=q.front();q.pop();
        st[x]=false;
        for(auto& y:edge[x]){
            if(dist[y.first] > dist[x]+y.second){
                dist[y.first]=dist[x]+y.second;
                cnt[y.first]=cnt[x]+1;
                if(cnt[y.first]>=n)return true;

                if(!st[y.first]){
                    q.push(y.first);
                    st[y.first]=true;
                }

            }
        }
    }
    return false;
}

int main(){
    int T;cin>>T;
    while(T--){
         cin>>n>>m;
        
        for(int i=1;i<=n;i++){
            edge[i].clear();
            dist[i]=INF;
            st[i]=0;
            cnt[i]=0;
        }
       
        for(int i=1;i<=m;i++){
            int a,b,c;cin>>a>>b>>c;
            if(c>=0){
                edge[a].push_back({b,c});
                edge[b].push_back({a,c});
            }
            else edge[a].push_back({b,c});
        }        
        if(spfa())cout<<"YES"<<'\n';
        else{
            cout<<"NO"<<'\n';
        }
    }
}