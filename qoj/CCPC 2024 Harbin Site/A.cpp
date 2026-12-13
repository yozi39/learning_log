#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;

const int N=105;
vector<PII> g[N];
map<tuple<int,int,int>,int> mp;
int cnt=1;

int dfs(int k,int l,int r){
    if(!k)return 1;
    auto t=make_tuple(k,l,r);
    if(mp.count(t))return mp[t];
    int m=1<<(k-1);
    vector<PII> e;
    if(l<m)e.push_back({dfs(k-1,l,min(r,m-1)),0});
    if(r>=m)e.push_back({dfs(k-1,max(l,m)-m,r-m),1});
    g[++cnt]=e;
    return mp[t]=cnt;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int l,r;cin>>l>>r;
    vector<PII> e;
    for(int k=0;k<20;k++){
        int m=1<<k,a=max(l,m),b=min(r,2*m-1);
        if(a<=b)e.push_back({dfs(k,a-m,b-m),1});
    }
    g[++cnt]=e;
    cout<<cnt<<'\n';
    for(int i=cnt;i>=1;i--){
        cout<<g[i].size();
        for(auto [v,w]:g[i])cout<<' '<<cnt-v+1<<' '<<w;
        cout<<'\n';
    }
}