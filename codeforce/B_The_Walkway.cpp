// https://codeforces.com/problemset/problem/1858/b
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,d;
LL s[N];
LL dp[N][2];

LL gd(int l,int r){
    return (r-l-1+d)/d;
}

void solve(){
    cin>>n>>m>>d;
    for(int i=1;i<=m;i++)cin>>s[i];

    LL osum = 0;s[0] = 1;s[m+1] = n+1;
    for(int i=1;i<=m+1;i++){
        osum+=gd(s[i-1],s[i]);
    }

    LL ret = 1e18,cnt = 0;
    for(int i=1;i<=m;i++){
        LL t = osum;
        t -= gd(s[i-1],s[i]);t-=gd(s[i],s[i+1]);
        t += gd(s[i-1],s[i+1]);
        
        if(t<ret){
            cnt = 0;
            ret = t;
        }
        if(t == ret)cnt++;
    }
    cout<<ret<<' '<<cnt<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}