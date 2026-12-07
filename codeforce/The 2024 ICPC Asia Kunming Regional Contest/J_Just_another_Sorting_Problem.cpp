#include<bits/stdc++.h>
using namespace std;

string s;
int n;

void solve(){
    cin>>n>>s;
    int cnt=0,x;
    for(int i=1;i<=n;i++){
        cin>>x;
        if(x!=i)cnt++;
    }

    if(n==2)cout<<"Alice\n";
    else if(n==3){
        if(cnt==2)cout<<s<<'\n';
        else cout<<(s=="Alice"?"Bob":"Alice")<<'\n';
    } else {
        if(s=="Alice"&&cnt==2)cout<<"Alice\n";
        else cout<<"Bob\n";
    }
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}