// https://codeforces.com/problemset/problem/1955/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 5e3 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
string s;
LL d[N];

void solve(){
    cin>>n;
    cin>>s;
    s = " " + s;

    int ans = 1;
    for(int k=1;k<=n;k++){
        for(int i=0;i<=n+1;i++) d[i]=0;
        LL cur = 0; bool ok = true;

        for(int i=1;i<=n;i++){
            cur += d[i];
            int now = (s[i]-'0') ^ (cur&1);
            if(now == 0){
                if(i+k-1 > n){ ok=false; break; }
                cur++;
                d[i+k]--;
            }
        }
        if(ok) ans = k;
    }
    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}