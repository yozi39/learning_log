// https://codeforces.com/problemset/problem/1623/C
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
LL h[N],t[N];

bool check(int x){
    for(int i=1;i<=n;i++)t[i]=h[i];

    for(int i=n;i>=3;i--){
        if(t[i]<x)return false;

        LL ass = min(h[i],t[i]-x)/3;
        t[i] -= 3*ass;
        t[i-1] += ass;
        t[i-2] += 2*ass;
    }

    for(int i=1;i<=n;i++){
        if(t[i]<x)return false;
    }
    return true;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>h[i];

    int l=1,r=1e9;
    while(l<r){
        int mid = (l+r+1)/2;
        if(check(mid)){
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    cout<<l<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}