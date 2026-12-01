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

int sg[N];

void sgg(){
    for(int x=1;x<=200;x++){
        set<int> st;                      // x 的所有后继的 SG 值
        for(int d=2;d<x;d++){
            if(x%d==0)st.insert(sg[x-d]); // 走到 x-d
        }
        int k = 0;
        while(st.count(k))k++;            // mex：找第一个没出现过的
        sg[x] = k;
        if(sg[x]==0)cout<<x<<' ';   // 只打印必败态
        // cout<<x<<":"<<sg[x]<<' ';
    }
}

int main(){
    int t;cin>>t;
    while(t--){
        cin>>n;
        if(n&1 || ((n&(n-1))==0 && (__lg(n)&1)))cout<<"Bob\n";
        else cout<<"Alice\n";
    }
}