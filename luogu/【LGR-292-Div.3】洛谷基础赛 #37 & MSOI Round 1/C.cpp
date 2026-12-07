#include<bits/stdc++.h>
using namespace std;

const int N=2e5+5;

int n,e,m,A;
int a[N],s[N],mx[N];
vector<int> edge[N];

int main(){
    cin>>n>>e>>m>>A;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=e;i++){
        int x,y;cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    for(int i=1;i<=m;i++)cin>>s[i];

    memset(mx,-1,sizeof mx);
    priority_queue<pair<int,int>> q;

    for(int i=1;i<=m;i++){
        int x=s[i];
        if(mx[x]<a[x]){
            mx[x]=a[x];
            q.push({mx[x],x});
        }
    }

    while(q.size()){
        auto [value,x]=q.top();q.pop();
        if(value!=mx[x])continue;

        for(auto next:edge[x]){
            if(next==A || a[next]>value || mx[next]>=value)continue;
            mx[next]=value;
            q.push({value,next});
        }
    }

    int ret=0;
    for(auto v:edge[A]){
        if(mx[v]!=-1){
            ret++;
        }
    }

    cout<<ret;
}