// https://codeforces.com/problemset/problem/1862/e
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,d;
LL a[N];

void solve(){
    cin>>n>>m>>d;
    for(int i=1;i<=n;i++)cin>>a[i];

    priority_queue<LL,vector<LL>,greater<LL>> heap;
    LL pos = 0,sum = 0,ans = 0;
    for(int i=1;i<=n;i++){
        if(a[i]>0){
            heap.push(a[i]);
            sum+=a[i];
            pos = i;
        }
        while(heap.size()>m){
            sum-=heap.top();
            heap.pop();
        }
        ans = max(ans,sum - i*d);
    }
    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}