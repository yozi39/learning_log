// https://codeforces.com/problemset/problem/2009/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;

LL S(LL i){ return i*k + i*(i-1)/2;}
bool check(LL i){ return 2*S(i) - S(n) >= 0;}

void solve(){
    cin>>n>>k;

    LL l = 1,r = n;
    while(l<r){
        LL mid = (l+r)/2;
        if(check(mid))r = mid;
        else l = mid+1;
    }

    LL ret = abs(2*S(l) - S(n));
    if(l>1) ret = min(ret, abs(2*S(l-1) - S(n)));
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}