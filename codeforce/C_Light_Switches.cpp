#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'

const int N = 1e6+5;

LL n,k;
LL a[N],c[N];

void add(LL l,LL r){
    if(l>r) return;
    c[l]++; c[r+1]--;
}

void solve(){
    cin>>n>>k;
    LL mx = 0;
    for(int i=1;i<=n;i++){ cin>>a[i]; mx = max(mx,a[i]); }

    for(int i=0;i<=2*k;i++) c[i] = 0;

    for(int i=1;i<=n;i++){
        LL d = (mx-a[i])%(2*k);
        if(d<k){
            add(0,k-1-d);
            add(2*k-d,2*k-1);
        } else {
            add(2*k-d,3*k-1-d);
        }
    }

    LL cur = 0;
    for(int p=0;p<2*k;p++){
        cur += c[p];
        if(cur==n){cout<<mx+p<<qp;return;}
    }
    cout<<-1<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
    return 0;
}