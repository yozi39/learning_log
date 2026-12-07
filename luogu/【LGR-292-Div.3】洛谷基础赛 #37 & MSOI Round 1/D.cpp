#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=505,M=2e4+5;
const LL INF=0x3f3f3f3f3f3f3f3f;

int n,m;
LL f[N][N];

struct Edge{
    int u,v,w;
}e[M];

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>e[i].u>>e[i].v>>e[i].w;
    }

    memset(f,0x3f,sizeof f);
    f[1][1]=0;

    for(int cnt=2;cnt<=n/2;cnt++){
        for(int i=1;i<=m;i++){
            int u=e[i].u,v=e[i].v,w=e[i].w;
            if(f[cnt-1][u]==INF)continue;
            f[cnt][v]=min(f[cnt][v],f[cnt-1][u]+w);
        }
    }

    LL ret=INF;
    for(int cnt=2;cnt<=n/2;cnt++){
        ret=min(ret,f[cnt][n]);
    }

    if(ret==INF)cout<<-1;
    else cout<<ret;
}