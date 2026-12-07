// https://codeforces.com/contest/2285/problem/B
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
string s;

void solve(){
    cin>>n>>k;
    cin>>s;

    LL cnt = 0;
    for(auto ch:s){
        if(ch=='0'){
            cnt++;
        }
    }

    LL mn = max(0LL,min(cnt,n-cnt)-k);
    LL mx = n-mn;
    cout<<mn*(mn+1)/2+mx*(mx+1)/2+1<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}