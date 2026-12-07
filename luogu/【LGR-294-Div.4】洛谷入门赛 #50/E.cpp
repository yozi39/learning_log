#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=1e7+5;

int f[N];
int prime[700000],cnt;

LL gcd(LL a,LL b){
    while(b){
        int t=a%b;
        a=b;
        b=t;
    }
    return a;
}

void init(int n){
    f[1]=1;

    for(int i=2;i<=n;i++){
        if(!f[i]){
            prime[++cnt]=i;
            f[i]=i;
        }
        for(int j=1;j<=cnt&&1LL*i*prime[j]<=n;j++){
            int p=prime[j];
            int v=i*p;

            if(i%p==0){
                f[v]=f[i];
                break;
            }else{
                f[v]=f[i]*p;
            }
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init(1e7);
    int t;
    cin>>t;

    while(t--){
        int x,y;
        cin>>x>>y;

        LL a=f[x];
        LL b=f[y];
        LL g=gcd(a,b);

        cout<<1ll*a/g*(b/g)<<'\n';
    }
}