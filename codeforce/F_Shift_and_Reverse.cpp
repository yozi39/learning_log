#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2e5+5;

LL n,a[N];

void solve(){
    LL n;cin>>n;
    int up=0,down=0;
    for (int i = 1; i <= n+1; i++) {
        if(i!=n+1){
            cin>>a[i];
        }
        else a[n+1]=a[1];
        
        if(i==1)continue;

        if(a[i]>a[i-1])up++;
        if(a[i]<a[i-1])down++;
    }
    
    if(up==1 || down==1){
        LL ret=1e18;
        for(int change=0;change<2;change++){
            if(change==0 && down!=1)continue;
            if(change==1 && up!=1)continue;
            LL pos;
            for (pos = 2;pos <= n; pos++) {
                if(change){
                    if(a[pos]>a[pos-1])break;
                } else {
                    if(a[pos]<a[pos-1])break;
                }
            }
            if(pos==n+1)pos=1;

            if(change){
                ret=min(ret,min(n-pos+2,pos));
            } else {
                if(pos==1)ret=0;
                else ret=min(ret,min(n-pos+1,pos+1));
            }
        }
        cout<<ret<<'\n';
    } else if(!up || !down){
        cout<<0<<'\n';
    } else {
        cout<<-1<<'\n';
    }
    
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while (t--) {
        solve();
    }
    return 0;
}