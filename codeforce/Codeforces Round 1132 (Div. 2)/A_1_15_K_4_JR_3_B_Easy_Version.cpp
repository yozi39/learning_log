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
    int len = n/2;
    int h = (n+1)/2;
    cout<<len*h<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}