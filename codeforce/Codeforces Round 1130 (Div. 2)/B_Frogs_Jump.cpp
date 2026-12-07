#include<bits/stdc++.h>
using namespace std;
#define qp '\n'

void solve(){
    int n;cin>>n;
    string s,t;cin>>s>>t;
    int cnt = 0;
    for(int i=0;i<n;i++){
        cnt += (s[i]=='f')+(t[i]=='f');
    }
    cout<<cnt%2<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--)solve();
}