// https://codeforces.com/problemset/problem/1715/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
LL a[N];

LL f(LL i){
    if(a[i]!=a[i-1]){
        return (i-1)*(n-i+1);
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }

    LL sum = n*(n+1)/2;
    for(int i=2;i<=n;i++){
        sum+=f(i);
    }

    while(m--){
        LL x,i;cin>>i>>x;

        sum -= f(i)+f(i+1);
        a[i] = x;
        sum += f(i)+f(i+1);
        cout<<sum<<qp;
    }
}