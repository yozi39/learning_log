#include<bits/stdc++.h>
using namespace std;
#define qp '\n'

void solve(){
    int n;cin>>n;
    int o = 0,e=0;

    for(int i=1;i<=n;i++){
        int x;cin>>x;
        if(x&1)o++;
        else e++;
    }

    if((o==1&&e==1) || (o==3&&e==0)){
        cout<<"Larpity\n";
    } else {
        cout<<"Moggity\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
}