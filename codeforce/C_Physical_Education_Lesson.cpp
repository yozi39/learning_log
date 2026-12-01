// https://codeforces.com/problemset/problem/1928/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,x;

void solve(){
    cin>>n>>x;
    set<LL> ret;
    LL c1 = n-x, c2 = n+x-2;

    for(LL i=1;i*i<=c1;i++){
        if(c1%i)continue;
        for(LL T : {i, c1/i})
            if(T%2==0 && T/2+1>=x) ret.insert(T/2+1);
    }

    for(LL i=1;i*i<=c2;i++){
        if(c2%i)continue;
        for(LL T : {i, c2/i})
            if(T%2==0 && T/2+1>=x) ret.insert(T/2+1);
    }

    cout<<ret.size()<<qp;
}
int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}