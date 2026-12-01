// https://codeforces.com/problemset/problem/1923/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],pre[N],prec[N],mn[N];

bool okR(int i,int mid){
    return pre[mid]-pre[i] > a[i] && prec[mid]-prec[i+1] > 0;
}
bool okL(int i,int mid){
    return pre[i-1]-pre[mid-1] > a[i] && prec[i-1]-prec[mid] > 0;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1] + a[i];
        prec[i] = prec[i-1] + (i>1 && a[i]!=a[i-1]);
        mn[i] = LINF;
    }

    for(int i=1;i<=n;i++){
        if((i<n && a[i+1]>a[i]) || (i>1 && a[i-1]>a[i])){ mn[i] = 1; continue; }

        if(i+2<=n && okR(i,n)){//判断无解
            int l=i+2,r=n;
            while(l<r){
                int mid = (l+r)/2;
                if(okR(i,mid)) r = mid;
                else l = mid+1;
            }
            mn[i] = min(mn[i],(LL)(l-i));
        }

        if(i-2>=1 && okL(i,1)){
            int l=1,r=i-2;
            while(l<r){
                int mid = (l+r+1)/2;
                if(okL(i,mid)) l = mid;
                else r = mid-1;
            }
            mn[i] = min(mn[i],(LL)(i-l));
        }
    }

    for(int i=1;i<=n;i++){
        if(mn[i]==LINF)cout<<-1<<' ';
        else cout<<mn[i]<<' ';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}