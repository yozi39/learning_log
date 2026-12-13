#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
typedef pair<LL,LL> PLL;

const int N=2e5+5;
const LL LINF=1e18;
LL a[N],rem[N],x[N],t[N];
queue<LL> q[N];

void solve(){
    LL n,m;cin>>n>>m;
    priority_queue<PLL,vector<PLL>,greater<PLL>> heap;

    for(int i=1;i<=n;i++){
        cin>>a[i];
        rem[i]=a[i];
        while(!q[i].empty())q[i].pop();
    }

    for(int i=1;i<=m;i++){
        cin>>x[i]>>t[i];
        q[t[i]].push(i);
    }

    for(int i=1;i<=n;i++){
        heap.push({q[i].empty()?LINF:q[i].front(),i});
    }

    LL cur=0;
    for(int i=1;i<=m;i++){
        // 消耗电量，前往当前充电站
        while(cur<x[i] && !heap.empty()){
            auto [pos,type]=heap.top();

            LL d=min(x[i]-cur,rem[type]);
            rem[type]-=d;
            cur+=d;

            if(!rem[type])heap.pop();
        }

        // 电量不足，无法继续前进
        if(cur<x[i]){
            cout<<cur<<'\n';
            return;
        }

        // 到达充电站，更新对应电瓶
        LL type=t[i];
        if(rem[type])heap.pop();

        rem[type]=a[type];
        q[type].pop();
        heap.push({q[type].empty()?LINF:q[type].front(),type});
    }

    // 用完所有剩余电量
    for(int i=1;i<=n;i++)cur+=rem[i];
    cout<<cur<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;cin>>t;
    while(t--)solve();
}