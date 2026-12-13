#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'
const int N = 4004005;

LL a,b,c,d,e,s[N],ret;
int l,r,cnt;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>a>>b>>c>>d>>e>>l>>r;

    for(int i=l;i<=r;i++){
        for(int j=l;j<=r;j++){
            s[++cnt] = c*i+d*j;
        }
    }
    sort(s+1,s+cnt+1);

    for(int i=l;i<=r;i++){
        for(int j=l;j<=r;j++){
            LL x = e-a*i-b*j;
            ret += upper_bound(s+1,s+cnt+1,x)
                 - lower_bound(s+1,s+cnt+1,x);
        }
    }

    cout<<ret<<qp;
}