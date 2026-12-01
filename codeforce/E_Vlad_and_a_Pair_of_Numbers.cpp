// https://codeforces.com/problemset/problem/1790/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

void solve(){
    LL x; cin>>x;

    if(x%2==1 || (x & (x/2))){
        cout<<-1<<'\n';
        return;
    }

    cout<<x/2*3<<' '<<x/2<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}
