// https://codeforces.com/problemset/problem/2028/B
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,b,c;

void solve(){
    cin>>n>>b>>c;
    if(b == 0){
        if(c >= n) cout<<n<<qp;
        else if(c >= n-2) cout<<n-1<<qp;
        else cout<<-1<<qp;
        return;
    }
    if(c>=n){cout<<n<<qp;return;}
    LL t = n-1;
    t-=c;
    t = t/b;

    cout<<n-t-1<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}