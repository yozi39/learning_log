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
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+1+n,greater<int>());
    LL ret = 0;
    for(int i=1;i<=n;i++){
        if(i&1 && !(a[i]&1)){
            ret += a[i];
        } else if(!(i&1) && a[i]&1){
            ret -= a[i];
        }
    }
    cout<<(ret>=0? (ret? "Alice":"Tie"):"Bob")<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}