#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const LL MOD = 1e9+7;

LL n,q;
int dp[2][302][302][4];
int cnt[303][303][303];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>q;
    string s;cin>>s;
    s = " "+s;

    LL m = 0;
    for(int i=1;i<=n;i++) if(s[i]=='?') m++;

    dp[0][0][0][3] = 1;
    LL qs = 0;
    for(int k=0;k<n;k++){
        int cur = k&1, nxt = cur^1;
        memset(dp[nxt],0,sizeof dp[nxt]);
        char ch = s[k+1];
        for(int i=0;i<=qs;i++)
            for(int j=0;i+j<=qs;j++)
                for(int x=0;x<4;x++){
                    int v = dp[cur][i][j][x];
                    if(!v) continue;
                    for(int y=0;y<3;y++){
                        if(ch!='?' && y!=ch-'a') continue;
                        if(y==x) continue;
                        int ni = i + (ch=='?' && y==0);
                        int nj = j + (ch=='?' && y==1);
                        int &t = dp[nxt][ni][nj][y];
                        t = (t + v) % MOD;
                    }
                }
        if(ch=='?') qs++;
    }

    int fin = n&1;
    for(int i=0;i<=m;i++)
        for(int j=0;i+j<=m;j++){
            LL sum = 0;
            for(int x=0;x<3;x++) sum += dp[fin][i][j][x];
            cnt[i+1][j+1][m-i-j+1] = sum % MOD;
        }

    for(int i=1;i<=m+1;i++) for(int j=1;j<=m+1;j++) for(int k=1;k<=m+1;k++)
        cnt[i][j][k] = (cnt[i][j][k] + cnt[i-1][j][k]) % MOD;
    for(int i=1;i<=m+1;i++) for(int j=1;j<=m+1;j++) for(int k=1;k<=m+1;k++)
        cnt[i][j][k] = (cnt[i][j][k] + cnt[i][j-1][k]) % MOD;
    for(int i=1;i<=m+1;i++) for(int j=1;j<=m+1;j++) for(int k=1;k<=m+1;k++)
        cnt[i][j][k] = (cnt[i][j][k] + cnt[i][j][k-1]) % MOD;

    while(q--){
        LL x,y,z;cin>>x>>y>>z;
        x=min(x,m);y=min(y,m);z=min(z,m);
        cout<<cnt[x+1][y+1][z+1]<<'\n';
    }
}