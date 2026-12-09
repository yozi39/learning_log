// https://codeforces.com/problemset/problem/1783/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 5e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
LL win[N];
struct node{
    LL n,id;
}a[N];

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i].n;
        a[i].id=i;
    }

    sort(a+1,a+1+n,[](node& a,node& b){
        return a.n<b.n;
    });

    LL sum=0,k=0,mx=0;
    for(int i=1;i<=n;i++){
        if(sum+a[i].n>m)break;
        sum+=a[i].n;
        k++;
        mx=max(mx,a[i].n);
    }

    LL rnk=n-k+1;
    if(k>0 && k<n){
        for(int i=1;i<=n;i++){
            if(a[i].id==k+1){
                if(i<=k || sum-mx+a[i].n<=m)
                    rnk--;
                break;
            }
        }
    }

    cout<<rnk<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}