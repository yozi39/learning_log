#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;

void solve(){
    cin>>n;
    if(n<4){cout<<-1<<qp;return;}
    int mo = (n&1)? n : n-1;
    for(int i=mo;i>=1;i-=2)cout<<i<<' ';
    cout<<4<<' '<<2<<' '; 
    for(int i=6;i<=n;i+=2)cout<<i<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}