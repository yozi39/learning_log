// https://codeforces.com/problemset/problem/1450/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],ans[N],cnt[N];

void solve(){
    cin>>n;
    bool one=0;
    fill(ans,ans+2+n,0);
    fill(cnt,cnt+2+n,0);
    for(int i=1;i<=n;i++){
        cin>>a[i];
        cnt[a[i]]++;
        if(a[i] == 1)one = 1;
    }
    ans[n] = one;

    if(one){
        int left = 1,right = n;
        for(int v=1;v<n;v++){
            int k = n-v;
            if(cnt[v]==1 && (a[left]==v || a[right]==v) && cnt[v+1]>=1){
                ans[k] = 1;
                if(a[left]==v) left++;
                else right--;
            } else {
                break;
            }
        }
    }

    bool perm = 1;
    for(int v=1;v<=n;v++){
        if(cnt[v]!=1) perm = 0;
    }
    ans[1] = perm;

    for(int i=1;i<=n;i++) cout<<ans[i];
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}