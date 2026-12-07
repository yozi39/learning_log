#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=5e3+5;

int n,m;
int w[N],v[N],c[N];
LL f[N];

int main(){
    int T;
    cin>>T;

    while(T--){
        cin>>n>>m;
        memset(f,0,sizeof f);

        for(int i=1;i<=n;i++){
            cin>>w[i]>>v[i]>>c[i];
        }

        for(int i=1;i<=n;i++){
            if(c[i]==1){
                for(int j=m;j>=w[i];j--){
                    f[j]=max(f[j],f[j-w[i]]+v[i]);
                }
            }
        }

        LL ans=f[m];
        for(int i=1;i<=n;i++){
            if(c[i]==-1){
                for(int num=1;num*w[i]<=m;num++){
                    ans=max(ans,
                            f[m-num*w[i]]+1LL*num*v[i]);
                }
            }
        }
        cout<<ans<<'\n';
    }
}