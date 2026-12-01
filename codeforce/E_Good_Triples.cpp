// https://codeforces.com/problemset/problem/1907/E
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
LL f[N];

void solve(){
    cin>>n;
    string s;s=" "+to_string(n);
    LL ret = 1;
    for(int i=1;i<=to_string(n).size();i++){
        ret*=f[s[i] - '0'];
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    f[1] = 3;f[0] = 1;
    for(int i=3;i<=11;i++)f[i-1] = f[i-2] + i;
    
    int t;cin>>t;
    while(t--)solve();
}