#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'

const int N = 2e5+5;

int n,x,a[N],b[N];

bool check(int k){
    int cnt = 0;
    for(int i=1;i<=n;i++){
        if((i==1 || a[i]-a[i-1]>k) &&
           (i==n || a[i+1]-a[i]>k)){
            b[++cnt] = a[i];
        }
    }

    int ret = 0;
    for(int i=1;i<=cnt;i++){
        ret++;
        if(i<cnt && b[i+1]-b[i]<=2LL*k)i++;
    }
    return ret<=x;
}

void solve(){
    cin>>n>>x;
    for(int i=1;i<=n;i++)cin>>a[i];

    int l = 1,r = 1e9;
    while(l<r){
        int mid = l+(r-l)/2;
        if(check(mid))r = mid;
        else l = mid+1;
    }
    cout<<l<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--)solve();
}