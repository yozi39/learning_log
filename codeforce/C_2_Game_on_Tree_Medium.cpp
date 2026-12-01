#include<bits/stdc++.h>
using namespace std;

const int N = 2e5+5;

int n,t;
int s;
vector<int> edge[N];
int sg[N],f[N];
bool st[N];

int _sg(int x){
    set<int> mp;
    if(f[x] != -1)return f[x];
    for(auto y:edge[x]){
        if(st[y])continue;
        st[y] = 1;
        mp.insert(_sg(y));
    }
    int k = 0;
    while(mp.count(k))k++;
    return f[x] = sg[x] = k;
}

int main(){
    cin>>n>>t;
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }
    cin>>s;
    memset(f,-1,sizeof f);

    st[s] = 1;
    cout<<(_sg(s)? "Ron":"Hermione");
}