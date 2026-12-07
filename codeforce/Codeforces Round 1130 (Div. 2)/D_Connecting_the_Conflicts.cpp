#include<bits/stdc++.h>
using namespace std;
#define qp '\n'
const int N = 2e5+5;

int deg[N],to[N];

void solve(){
    int k;cin>>k;
    int s = 0,p = 1;

    for(int i=1;i<=k;i++){
        int n;cin>>n;
        for(int j=1;j<=n;j++)deg[j] = 0;

        for(int j=1;j<n;j++){
            int a,b;cin>>a>>b;
            deg[a]++,deg[b]++;
            to[a] = b,to[b] = a;
        }

        if(!s && n>1){
            for(int j=1;j<=n;j++){
                if(deg[j]==1){
                    s = i;
                    p = to[j];
                    break;
                }
            }
        }
    }

    if(!s)s = 1;
    for(int i=1;i<=k;i++){
        if(i==s)continue;
        cout<<s<<' '<<p<<' '<<i<<' '<<1<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--)solve();
}