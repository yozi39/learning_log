#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=505,INF=0x3f3f3f3f;

int a,b;
int d[N],st[N],edge[N][N];

LL pirm(){
    memset(d,0x3f,sizeof d);
    d[1]=0;
    int ret=0;
    for(int i=1;i<=b;i++){
        int t=0;
        for(int j=1;j<=b;j++){
            if(!st[j] && d[j]<d[t])
                t=j;
        }

        if(d[t]==INF) return INF;
        ret+=d[t];
        st[t]=true;

        for(int j=1;j<=b;j++){
            d[j]=min(d[j],edge[t][j]);
        }
    }
    return ret;
}

int main(){
    cin>>a>>b;
    for(int i=1;i<=b;i++){
        for(int j=1;j<=b;j++){
            cin>>edge[i][j];
            if(i != j){
                if(edge[i][j] == 0 || edge[i][j] > a){
                    edge[i][j] = a;
                }
            }
        }
    }

    LL ans=pirm()+a;

    cout<<ans;
}