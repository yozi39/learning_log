// https://codeforces.com/problemset/problem/1909/D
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
LL a[N],b[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i] = a[i] - k;
    }

    sort(b+1,b+1+n);
    if(b[1]==0 && b[n]==0){
        cout<<0<<qp;
        return;
    }
    if(b[1]<=0 && b[n]>=0){
        cout<<-1<<qp;
        return;
    }

    LL g = b[1];
    for(int i=2;i<=n;i++){
        g = __gcd(g,b[i]);
    }
    
    LL ret = 0;
    for(int i=1;i<=n;i++){
        ret+=(b[i]/g - 1);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}