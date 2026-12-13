#include<bits/stdc++.h>
using namespace std;

typedef long long LL;

const int N = 15;
pair<char,LL> cmd[N];

void get(LL i){
    switch(cmd[i].first){
        case 'N':
            cout<<(cmd[i+1].first=='W'?'L':'R');
            break;
        case 'S':
            cout<<(cmd[i+1].first=='E'?'L':'R');
            break;
        case 'W':
            cout<<(cmd[i+1].first=='S'?'L':'R');
            break;
        case 'E':
            cout<<(cmd[i+1].first=='N'?'L':'R');
            break;
    }
    cout<<'\n';
}

void solve(){
    LL n;cin>>n;
    for(int i=1;i<=n;i++)cin>>cmd[i].first>>cmd[i].second;

    cout<<2*n-1<<' '<<cmd[1].first<<'\n';

    for(int i=1;i<=n;i++){
        if(i!=1)get(i-1);
        cout<<"Z "<<cmd[i].second<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;cin>>t;
    while(t--)solve();
}