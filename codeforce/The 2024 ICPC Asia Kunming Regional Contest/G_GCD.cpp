#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

LL a,b;
int ans;

void dfs(LL a,LL b,int cnt){
    // 消去共同因子，保证a<=b
    if(a>b)swap(a,b);
    LL g = __gcd(a,b);
    a /= g;
    b /= g;
    
    // a==1时更新答案并返回
    if(a==1){
        ans = min(ans,cnt+2);
        return;
    }
    
    // 根据cnt和ans剪枝
    if(cnt+2>=ans)return;
    
    // 递归尝试两种操作
    dfs(a-1,b,cnt+1);
    dfs(a,b-1,cnt+1);
}

void solve(){
    cin>>a>>b;
    ans = 26;
    dfs(a,b,0);
    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}