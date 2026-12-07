//https://codeforces.com/problemset/problem/1156/B
#include<bits/stdc++.h>
using namespace std; 

void solve(){
    string s;
    cin>>s;s = " "+s;
    vector<char> a,b;
    for(int i=1;i<s.size();i++){
        if(s[i]%2){
            a.push_back(s[i]);
        } else {
            b.push_back(s[i]);
        }
    }
    sort(a.begin(),a.end());
    sort(b.begin(),b.end());

    if(a.empty() || b.empty()){
        cout<<s.substr(1)<<"\n";
        return;
    }

    if(b.back()-a.front()>1){
        for(auto ch:b)cout<<ch;
        for(auto ch:a)cout<<ch;
        cout<<"\n";
    } else if(a.back()-b.front()>1){
        for(auto ch:a)cout<<ch;
        for(auto ch:b)cout<<ch;
        cout<<"\n";
    } else {
        cout<<"No answer\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}