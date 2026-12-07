// https://codeforces.com/contest/2294/problem/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,mx;
LL a[N],dp[128];

void solve(){
    cin>>n;
    mx=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        mx|=a[i];
    }

    LL ans=0;
    for(int b=0;b<7;b++){
        LL cnt=0,base=0;
        for(int i=1;i<=n;i++){
            if((a[i]>>b)&1){
                cnt++;
                base|=a[i];
            }
        }
        if(!cnt)continue;

        LL need=(mx&~base)>>(b+1);
        if(need==0){
            ans=max(ans,n-cnt);
            continue;
        }

        bool vis[128]={};
        for(int i=1;i<=n;i++){
            if(!((a[i]>>b)&1))
                vis[(a[i]>>(b+1))&need]=1;
        }

        fill(dp,dp+128,LINF);
        dp[0]=0;
        for(int st=0;st<1<<(6-b);st++){
            if(dp[st]==LINF)continue;
            for(int j=1;j<1<<(6-b);j++){
                if(vis[j]){
                    dp[st|j]=min(dp[st|j],dp[st]+1);
                }
            }
        }

        ans=max(ans,n-cnt-dp[need]);
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}