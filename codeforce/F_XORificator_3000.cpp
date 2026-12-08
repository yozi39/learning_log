// https://codeforces.com/problemset/problem/2036/F
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL l,r,i,k;

LL getf(LL r){
    if(r<0) return 0;
    LL ret = 0;
    switch (r%4){
        case 0:
            ret = r;
            break;
        case 1:
            ret = 1;
            break;
        case 2:
            ret = r+1;
            break;
        case 3:
            ret = 0;
            break;
    }

    return ret;
}

void solve(){
    cin>>l>>r>>i>>k;
    LL T = 1LL<<i;

    LL ret = getf(r);
    ret = ret^getf(l-1);

    LL mlo,mhi;
    if(l>k) mlo = (l-k+T-1)/T;
    else mlo = 0;
    if(r>=k) mhi = (r-k)/T;
    else mhi = -1;

    LL cnt = mhi-mlo+1;
    LL tmp = 0;
    if(cnt>0){
        tmp = (getf(mhi)^getf(mlo-1))<<i;
        if(cnt%2==1) tmp |= k;
    }

    cout<<(ret^tmp)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}