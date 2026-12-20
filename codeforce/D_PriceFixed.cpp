// https://codeforces.com/problemset/problem/1539/D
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
struct node{
    LL a,b;
}a[N];


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i].a>>a[i].b;
    }

    sort(a+1,a+1+n,[](const node& a,const node& b){
        return a.b<b.b;
    });

    LL cnt=0,ret=0;
    for(int l=1,r=n;l<=r;){
        if(cnt>=a[l].b){
            ret+=a[l].a;
            cnt+=a[l].a;
            l++;
        } else {
            LL need=a[l].b-cnt;
            LL tmp=min(need,a[r].a);

            ret+=tmp*2;
            cnt+=tmp;
            a[r].a-=tmp;

            if(!a[r].a)r--;
        }
    }
    cout<<ret;
}