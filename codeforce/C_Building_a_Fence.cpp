// https://codeforces.com/problemset/problem/1469/C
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
LL h[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>h[i];

    LL lo=h[1],hi=h[1];
    for(int i=2;i<=n;i++){
        lo-=k-1;
        hi+=k-1;

        LL top=h[i]+k-1;
        if(i==n)top=h[i];

        lo=max(lo,h[i]);
        hi=min(hi,top);

        if(lo>hi){ 
            cout<<"NO\n";
            return;
        }
    }
    cout<<"YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}