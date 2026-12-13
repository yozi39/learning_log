#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

LL n;
vector<LL> p;

void solve(){
    cin>>n;
    p.clear();

    for(LL i=1;i<=n/i;i++){
        if(n%i==0){
            p.push_back(i);
            if(i!=n/i)p.push_back(n/i);
        }
    }
    sort(p.begin(),p.end());

    LL ret=1;
    for(int i=0;i+1<p.size();i++){
        ret+=n/p[i]*(p[i+1]-p[i]);
    }
    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;cin>>t;
    while(t--)solve();
}