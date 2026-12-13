#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=2e5+5;

struct node{
    LL l,r,w;
}a[N];

LL pre[N],sum[N];

void solve(){
    LL n,m;cin>>n>>m;
    LL low=0,base=0;
    for(int i=1;i<=n;i++){
        cin>>a[i].w>>a[i].l>>a[i].r;
        low+=a[i].l;
        base+=a[i].l*a[i].w;
    }

    sort(a+1,a+n+1,[](node& a,node& b){
        return a.w>b.w;
    });

    for(int i=1;i<=n;i++){
        pre[i]=pre[i-1]+a[i].r-a[i].l;
        sum[i]=sum[i-1]+(a[i].r-a[i].l)*a[i].w;
    }

    LL mx=0;
    for(int i=1;i<=n;i++){
        LL step=m-low+a[i].l;
        LL add=base-a[i].l*a[i].w;

        if(step>=pre[i-1]){
            add+=sum[i-1]+(step-pre[i-1])*a[i].w;
        }else{
            LL pos=upper_bound(pre,pre+i,step)-pre-1;
            add+=sum[pos]+(step-pre[pos])*a[pos+1].w;
        }

        mx=max(mx,add);
    }
    cout<<mx<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
}