#include<bits/stdc++.h>
using namespace std;

#define qp '\n'

void solve(){
    int n,m;cin>>n>>m;
    string p,q;cin>>p>>q;
    int cnt[26] = {};

    for(auto c:p)cnt[c-'a']++;
    for(auto c:q)cnt[c-'a']--;

    cnt['s'-'a']--;
    cnt['i'-'a']--;
    cnt['x'-'a']--;

    for(int i=0;i<26;i++){
        if(cnt[i]!=0){
            cout<<"NO"<<qp;
            return;
        }
    }
    cout<<"YES"<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}