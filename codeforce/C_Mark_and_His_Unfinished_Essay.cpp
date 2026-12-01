#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'
const int N = 50;

LL n,c,q;
string s;
LL l[N],st[N];

void solve(){
    cin>>n>>c>>q>>s;
    s=" "+s;
    LL len=n;
    for(int i=1;i<=c;i++){
        LL r;
        cin>>l[i]>>r;
        st[i]=len+1;
        len+=r-l[i]+1;
    }
    while(q--){
        LL k; cin>>k;
        while(k>n){
            int i=upper_bound(st+1,st+c+1,k)-st-1;
            k=l[i]+(k-st[i]);
        }
        cout<<s[k]<<qp;
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}