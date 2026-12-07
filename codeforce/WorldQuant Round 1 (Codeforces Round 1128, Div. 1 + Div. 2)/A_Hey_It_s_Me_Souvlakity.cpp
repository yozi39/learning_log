#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n;string s;
    cin>>n>>s;

    int cnt=count(s.begin(),s.end(),'1');

    if(cnt==1)cout<<0<<'\n';
    else if(cnt==2)cout<<1<<'\n';
    else{
        int l=s.find('1');
        int r=s.rfind('1');
        cout<<r-l<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
}