#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2e5+5;

LL n,z;
LL a[N];
bool st[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>z;
    for (int i = 1; i <= n; i++) {
        cin>>a[i];
    }
    sort(a+1,a+1+n);

    LL ret = 0;
    for(int l=1,r=n/2+1;l<=n/2;l++){
        while(r<=n && abs(a[l]-a[r])<z){
            r++;
        }

        if(r<=n){
            ret++;
            r++;
        }
    }
    cout<<ret<<'\n';
    
    return 0;
}