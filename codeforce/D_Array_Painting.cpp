#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
int a[N];
bool st[N];

int main(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL ret = 0;
    for(int i=1;i<=n;i++){
        if(!a[i])continue;

        int l = i,r = i;
        bool has2=(a[l]==2);
        while(r+1<=n && a[r+1]){
            r++;
            has2 = (has2||a[r]==2? 1:0);
        }

        ret++;
        for(int i=l;i<=r;i++)st[i] = 1;

        if(has2){
            st[l-1] = st[r+1] = 1;
        } else {
            if(l>1 && !st[l-1])st[l-1] = 1;
            else st[r+1] = 1;
        }
        i=r+1;
    }

    for(int k=1;k<=n;k++) if(!st[k]) ret++;
    cout<<ret<<qp;
}