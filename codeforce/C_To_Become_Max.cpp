// https://codeforces.com/problemset/problem/1856/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e3 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL a[N];
LL pre[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    reverse(a+1,a+1+n);

    LL ret = *max_element(a+1,a+1+n);
    for(int l=1;l<=n;l++){
        LL h = a[l], C = 0, mn = 4e18;// h=顶端垫满的高度，C=垫满总代价，mn=垫得最少那格垫了几次
        for(int r=l+1;r<=n;r++){
            if(a[r] >= h+1) break;// 本来就够高 → 新地基，这条台阶结束
            h++;
            C += h - a[r];
            mn = min(mn, h - a[r]);
            LL m = r - l;// 要垫的格数
            LL d = (C <= k) ? 0 : (C - k + m - 1) / m;// 钱不够就整条降 d 级（向上取整）
            if(d <= mn) ret = max(ret, h - d);
        }
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}