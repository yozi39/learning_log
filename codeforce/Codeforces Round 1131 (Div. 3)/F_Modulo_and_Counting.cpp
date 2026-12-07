#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N=4005;
const int MOD=998244353;

int n,m;
int f[N],g[N],s[N];

void solve(){
    cin>>n>>m;
    int k=m+2;

    for(int i=1;i<=k;i++)f[i]=0;
    f[k]=1;

    for(int i=2;i<=n;i++){
        s[0]=0;
        for(int j=1;j<=k;j++){
            s[j]=(s[j-1]+f[j])%MOD;
        }

        for(int j=1;j<=k;j++){
            int r=min(k,2*j-1);
            g[j]=(s[r]-s[j-1]+MOD)%MOD;
            if(j==1){
                g[j]=(g[j]+f[2])%MOD;
            }
        }

        for(int j=1;j<=k;j++)f[j]=g[j];
    }

    cout<<(f[1]+f[2])%MOD<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}