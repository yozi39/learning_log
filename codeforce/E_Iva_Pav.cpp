#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2e5+5;

LL n;
LL a[N];
int cnt[30][N];

LL get(int l,int r){
    LL ret = 0;
    for(int b=0;b<30;b++)
        if(cnt[b][r]-cnt[b][l-1] == r-l+1) ret |= 1LL<<b;
    return ret;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    for(int b=0;b<30;b++)
        for(int i=1;i<=n;i++)
            cnt[b][i] = cnt[b][i-1] + (a[i]>>b&1);

    int q;cin>>q;
    while(q--){
        LL l,k;cin>>l>>k;
        if(a[l]<k){cout<<-1<<' ';continue;}

        LL L = l,R = n;
        while(L<R){
            LL mid = (L+R+1)/2;
            if(get(l,mid)>=k) L = mid;
            else R = mid-1;
        }
        cout<<L<<' ';
    }
    cout<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
    return 0;
}
