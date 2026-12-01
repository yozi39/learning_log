// https://codeforces.com/problemset/problem/1950/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
string s;

void solve(){
    cin>>n>>s;
    s = " "+s;

    for(int k=1;k<=n;k++){
        if(n%k)continue;

        LL cnt = 0;
        for(int j=1;j<=k;j++){
            int c[26] = {0};
            for(int i=j;i<=n;i+=k) c[s[i]-'a']++;
            int mx = *max_element(c,c+26);
            cnt += n/k - mx;
        }

        if(cnt<=1){cout<<k<<qp;return;}
    }
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}