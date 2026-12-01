// https://codeforces.com/problemset/problem/1872/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,q;
LL a[N],pre[N];
string s;

void solve(){
    cin>>n;
    LL o=0,one=0;pre[0] = 0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        o ^= a[i];
        pre[i] = pre[i-1]^a[i];
    }
    cin>>s;cin>>q;
    s = " "+s;
    for(int i=1;i<=n;i++){
        if(s[i] == '1')one^=a[i];
    }

    while(q--){
        int op;cin>>op;
        if(op == 1){
            int l,r;cin>>l>>r;
            one ^= pre[r]^pre[l-1];
        } else {
            int g;cin>>g;
            if(g){
                cout<<one<<' ';
            } else {
                cout<<(o^one)<<' ';
            }
        }
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}