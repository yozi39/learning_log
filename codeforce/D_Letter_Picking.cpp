#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 2005;

int dp[N][N];

LL n;

int cmp(char a,char b){ 
    return a<b ? 1 : (a==b ? 0 : -1); 
}

void solve(){
    string s;
    cin>>s;s = " "+s;
    n = s.size()-1;
    for(int i=1;i<n;i++){
        if(s[i] == s[i+1]){
            dp[i][i+1] = 0;
        } else {
            dp[i][i+1] = 1;
        }
    }

    LL ret = 0;
    for(int len = 2;len<=n;len+=2){
        for(int l=1;l+len-1<=n;l++){
            int r = l+len-1;
            int r1 = dp[l+2][r]   ? dp[l+2][r]   : cmp(s[l],s[l+1]);
            int r2 = dp[l+1][r-1] ? dp[l+1][r-1] : cmp(s[l],s[r]);
            int r3 = dp[l+1][r-1] ? dp[l+1][r-1] : cmp(s[r],s[l]);
            int r4 = dp[l][r-2]   ? dp[l][r-2]   : cmp(s[r],s[r-1]);
            dp[l][r] = max(min(r1,r2), min(r3,r4));
        }
    }

    if(dp[1][n] == 1)cout<<"Alice\n";
    else if(!dp[1][n])cout<<"Draw\n";
    else if(dp[1][n] == -1)cout<<"Bob\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}