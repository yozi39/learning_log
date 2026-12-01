// https://codeforces.com/problemset/problem/1800/E1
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
string origin,aim;

void solve(){
    cin>>n>>k;
    cin>>origin>>aim;

    for(int i=0;i<n;i++){
        char ch = origin[i];
        if(i-3<0 && i+3>=n){
            if(ch != aim[i]){
                cout<<"NO\n";
                return;
            }
        }
    }
    string a=origin,b=aim;
    sort(a.begin(),a.end()); sort(b.begin(),b.end());
    if(a!=b){ cout<<"NO\n"; return; }

    cout<<"YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}