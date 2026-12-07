#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 100 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,k;
int a[N];

void solve(){
    cin>>n>>k;
    int cnt[N] = {};
    for(int i=1;i<=n;i++){
        cin>>a[i];
        cnt[a[i]]++;
    }
    int g = n/k,sum = 0;
    for(int i=0;i<g;i++){
        sum += cnt[i];
        if(!cnt[i] || sum<k){
            cout<<i<<qp;
            return;
        }
        sum -= k;
    }
    cout<<g<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}