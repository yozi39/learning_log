// https://codeforces.com/problemset/problem/1927/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;
const int N = 1e6+5;

LL n,k;
LL a[N];

void solve(){
    cin>>n>>k;

    LL cur = 1;
    for(int j=1;j<=k;j++){
        LL c = (n-j)/k + 1;
        if(j%2==1){
            for(int i=j;i<=n;i+=k) a[i] = cur++;
        } else {
            LL v = cur+c-1;
            for(int i=j;i<=n;i+=k) a[i] = v--;
            cur += c;
        }
    }

    for(int i=1;i<=n;i++)cout<<a[i]<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}