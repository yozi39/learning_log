// https://codeforces.com/problemset/problem/1907/D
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
struct node{ LL l,r; }a[N];

bool check(LL x){
    LL bl = 0, br = 0;
    for(int i=1;i<=n;i++){
        bl = max(bl - x, a[i].l);
        br = min(br + x, a[i].r);
        if(bl > br) return false;
    }
    return true;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i].l>>a[i].r;

    LL l = 0,r = 1e9;
    while(l<r){
        LL mid = (l+r)/2;
        if(check(mid))r = mid;
        else l = mid+1;
    }
    cout<<r<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}