#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
typedef pair<LL,LL> PLL;
LL n;


void solve(){
    string s;cin>>s;
    n=s.size();
    s=" "+s;
    if(s[1]=='-'||s[n]=='-'||s[n-1]=='-'||s[n-2]=='-'){
        cout<<"No\n";
        return;
    }

    LL p=n;
    while(p>=1&&s[p]=='>')p--;
    if(p==0){
        cout<<"No\n";
        return;
    }

    vector<PLL> ret;
    for(int i=n;i>=p+3;i--){
        ret.push_back({1,i});
    }
    for(int i=2;i<p;i++){
        if(s[i]=='>')ret.push_back({i,p+4-i});
    }

    cout<<"Yes "<<ret.size()<<'\n';
    for(auto [x,y]:ret)cout<<x<<' '<<y<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;cin>>t;
    while(t--)solve();
}