#include<bits/stdc++.h>
using namespace std;
#define qp '\n'
const int N = 105;

int n,k,a[N];

int get(){
    bool st[N] = {};
    for(int i=1;i<=n-k+1;i++)st[a[i]] = true;
    int ret = 0;
    while(st[ret])ret++;
    return ret;
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    int best = get(),x = -1,y = -1;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            swap(a[i],a[j]);
            int cur = get();
            if(cur>best){
                best = cur;
                x = i,y = j;
            }
            swap(a[i],a[j]);
        }
    }

    if(x==-1)cout<<-1<<qp;
    else cout<<x<<' '<<y<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--)solve();
}