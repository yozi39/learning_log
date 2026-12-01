#include<bits/stdc++.h>
using namespace std;

const int N=2e5+5;

int n,k,a[N];

bool check(int x,int p){
    int cnt=0;
    for(int i=1;i<=n;i++){
        // p=0限制子序列奇数位，p=1限制偶数位
        if(cnt%2==p && a[i]>x)continue;
        cnt++;
        if(cnt>=k)return true;
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    int l=1,r=1e9;
    while(l<r){
        int mid=(l+r)/2;
        if(check(mid,0)||check(mid,1))r=mid;
        else l=mid+1;
    }
    cout<<l<<'\n';
}