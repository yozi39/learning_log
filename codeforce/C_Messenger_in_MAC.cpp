// https://codeforces.com/problemset/problem/1935/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e3 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,L;
struct node{ LL a,b; }a[N];

void solve(){
    cin>>n>>L;
    for(int i=1;i<=n;i++)cin>>a[i].a>>a[i].b;

    sort(a+1,a+1+n,[](node& x,node& y){ return x.b<y.b; });

    LL ret = 0;
    for(int l=1;l<=n;l++){                    
        priority_queue<LL> heap;              
        LL sum = 0;                           
        for(int r=l;r<=n;r++){                
            heap.push(a[r].a);
            sum += a[r].a;
            while(!heap.empty() && sum > L - (a[r].b - a[l].b)){
                sum -= heap.top(); heap.pop();
            }
            ret = max(ret,(LL)heap.size());
        }
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}