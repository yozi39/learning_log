#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,k;
LL a[N],b[N];

void solve(){
    cin>>n>>k;
    int x = 0,y = 0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        x += a[i]&1;
    }
    for(int i=1;i<=n;i++){
        cin>>b[i];
        y += b[i]&1;
    }

    bool flag;
    if(k&1)flag = x<=y;
    else flag = x>=y;
    cout<<(flag? "YES\n":"NO\n");
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}