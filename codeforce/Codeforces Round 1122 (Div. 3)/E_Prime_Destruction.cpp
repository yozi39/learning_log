#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=2e5+5;

int p[N],st[N],cnt;
LL dp[N];
vector<int> fac[N];

void get_prime(){
    for(LL i=2;i<N;i++){
        if(!st[i]){
            p[++cnt] = i;
        }
        for(LL j=1;p[j]>0 && i*p[j]<N;j++){
            st[i*p[j]] = true;
            if(i%p[j] == 0) break;
        }
    }
}

int main(){
    int T;cin>>T;

    get_prime();
    for(int i=1;i<=cnt;i++){
        for(int j=p[i];j<N;j+=p[i]){
            fac[j].push_back(p[i]);
        }
    }

    while(T--){
        int n,k;
        int maxn=-1e9;
        int a[N];
        memset(dp,0x3f,sizeof dp);

        cin>>n>>k;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            maxn = max(maxn,a[i]);
        }

        for(int i=0;i<=k;i++){
            dp[i]=0;
        }

        for(int x=k+1;x<=maxn;x++){
            for(auto v:fac[x]){
                dp[x] = min(dp[x],1ll + v * dp[x/v]);
            }
        }

        LL ret = 0;
        for(int i=1;i<=n;i++){
            ret+=dp[a[i]];
        }

        cout<<ret<<'\n';
    }
}
// 题眼“只给我一个 x，把它全部变成 ≤k，最少多少次？”