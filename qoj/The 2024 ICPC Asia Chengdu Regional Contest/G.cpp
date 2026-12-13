#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1e5+5;

LL n;
LL a[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    
    LL x,y,z;
    set<LL> mp;
    bool ok=true;
    for(int i=2;i<=n;i++){
        x = a[i-1] & a[i];
        y = a[i]^x;
        z = a[i-1]^x;

        mp.insert(0);
        mp.insert(x);
        mp.insert(y);
        mp.insert(z);
        mp.insert(x|y);
        mp.insert(x|z);
        mp.insert(y|z);
        mp.insert(x|y|z);
    }

    cout<<mp.size()<<'\n';
}