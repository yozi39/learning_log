#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 2e5+5;

int n,k;
int a[N],pre[N];

bool check(int x){
    pre[0] = 0;
    for(int i=1;i<=n;i++){
        pre[i] = pre[i-1]+(a[i]>=x?1:-1);
    }

    int mn = 0;
    for(int r=k;r<=n;r++){
        mn = min(mn,pre[r-k]);
        if(pre[r]>mn)return true;
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    int l = 1,r = n;
    while(l<r){
        int mid = (l+r+1)/2;
        if(check(mid))l = mid;
        else r = mid-1;
    }
    cout<<l<<qp;
}