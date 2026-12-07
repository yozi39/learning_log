#include<bits/stdc++.h>
using namespace std;
const int N=5e3+10,MOD=80112002;
int n,m;
vector<int> a[N];
int f[N];

int in[N],out[N],li[N],pos;
void tuopu(){
    queue<int> q;
    for(int i=1;i<=n;i++){
        if(!in[i]){
            f[i]=1;
            q.push(i);
        }
    }

    while(q.size()){
        int x=q.front();q.pop();

        for(auto y:a[x]){
            f[y] = (f[y]+f[x])%MOD;
            in[y]--;
            if(!in[y]){
                q.push(y);
            }
        }
    }
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int ta,tb;cin>>ta>>tb;
        a[ta].push_back(tb);
        in[tb]++;out[ta]++;
    }

    int ret=0;
    tuopu();
    for(int i=1;i<=n;i++){
        if(out[i]==0){
            ret=(ret+f[i])%MOD;
        }
    }
    cout<<ret;
}