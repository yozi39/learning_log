// https://codeforces.com/contest/2289/problem/A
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
    LL x;cin>>x;
    LL cntji=1,cntou=0;
    while(x%2==0){
        cntou++;
        x/=2;
    }
    cout<<(cntji==cntou?"No":"Yes")<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}