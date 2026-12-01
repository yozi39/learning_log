#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 105,M = 1e4+5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

int n;
int a[N],b[N];
bool dp[N][M];            // dp[i][j]: 只看前 i 个位置，Σa 能否恰好凑成 j

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)cin>>b[i];

    LL S = 0,Q = 0;       // S: 所有数的总和；Q: 所有数的平方和
    for(int i=1;i<=n;i++){
        S += a[i]+b[i];
        Q += a[i]*a[i]+b[i]*b[i];
    }

    for(int i=0;i<=n;i++)
        for(int j=0;j<=S;j++)
            dp[i][j] = false;          // 多组数据：只清到 S
    dp[0][0] = true;
    for(int i=1;i<=n;i++){
        for(int j=0;j<=S;j++){
            if(j>=a[i] && dp[i-1][j-a[i]])dp[i][j] = true;   // 位置 i 选 a[i] 进 a
            if(j>=b[i] && dp[i-1][j-b[i]])dp[i][j] = true;   // 位置 i 选 b[i] 进 a
        }
    }

    LL ret = LINF;
    for(LL s=0;s<=S;s++){
        if(dp[n][s])ret = min(ret,(n-2)*Q + s*s + (S-s)*(S-s));
    }
    cout<<ret<<'\n';
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}
