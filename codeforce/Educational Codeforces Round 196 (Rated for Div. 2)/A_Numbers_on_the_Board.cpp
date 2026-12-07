#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

int l,r;

void solve(){
    cin>>l>>r;
    int n = r-l+1;                 // 黑板上一共几个数
    int ret = n-1;                 // 不经过 0：只留 1 个数
    if(l<=0 && r>=0){
        int m = min(-l,r);         // 从 0 往两边能同时扩几步
        int keep = 2*m+1;          // -m..m 这些数和为 0
        if(keep < n)keep++;        // 还有剩的数，就再多留一个 x 当美丽数
        ret = min(ret,n-keep);
    }
    cout<<ret<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}
