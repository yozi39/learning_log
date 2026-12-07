// https://codeforces.com/contest/2285/problem/A
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 105 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],p[N],ret[N];

void solve(){
    cin>>n;
    if(n<=3){
        cout<<-1<<qp;
        return;
    }

    for(int i=1;i<=n;i++){
        a[i] = i;
    }
    swap(a[1],a[4]);

    for(int i=1;i<=n;i++){
        if(i>1){
            cout<<' ';
        }
        cout<<a[i];
    }
    cout<<qp;
}


int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}