#include<bits/stdc++.h>
using namespace std;

typedef long long LL;

const int N = 2e5+5;

int n;
LL a[N],b[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i] = -a[i];
        if(i&1)b[i] = -b[i];
    }

    sort(b+1,b+1+n,[](LL& a,LL& b){
        return abs(a) > abs(b);
    });

    LL ret = 0,cnt1 = 0,cnt0 = 0;
    for(int i=1;i<=n;i++){
        if(b[i]>=0){
            if(cnt1<(n+1)/2){
                cnt1++;
                ret+=b[i];
            } else {
                ret -= b[i];
            }
        } else {
            if(cnt0<n/2){
                cnt0++;
                ret-=b[i];
            } else {
                ret+=b[i];
            }
        }
    }
    cout<<ret<<'\n';
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}