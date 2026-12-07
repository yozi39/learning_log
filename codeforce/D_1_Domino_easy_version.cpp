// https://codeforces.com/problemset/problem/1551/D1
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m,k;

void solve(){
    cin>>n>>m>>k;
    if(n&1){
        int row = (n-1)/2,line = m/2;
        k-=m/2;

        if(!(k&1) && k>=0 && k<=row*line*2){
            cout<<"YES\n";
            return;
        }
    } else if(m&1){
        int row = n/2,line = (m-1)/2;

        if(!(k&1) && k<=row*line*2){
            cout<<"YES\n";
            return;
        }
    } else if(!(n&1) && !(m&1)){
        int row = n/2,line = m/2;

        if(!(k&1) && k<=row*line*2){
            cout<<"YES\n";
            return;
        }
    }

    cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}