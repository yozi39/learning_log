// https://codeforces.com/problemset/problem/1806/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 4e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL p[N];

void solve(){
    cin>>n;
    for(int i=1;i<=2*n;i++)cin>>p[i];

    LL ret = 0;
    for(int i=1;i<=2*n;i++)ret += abs(p[i]);

    if(n==1)ret = min(ret,abs(p[1]-p[2]));

    if(n==2){
        LL s = 0;
        for(int i=1;i<=4;i++)s += abs(p[i]-2);
        ret = min(ret,s);
    }

    if(n%2==0){
        LL s = 0;
        for(int i=1;i<=2*n;i++)s += abs(p[i]+1);
        for(int j=1;j<=2*n;j++)ret = min(ret,s-abs(p[j]+1)+abs(p[j]-n));
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}