// https://codeforces.com/problemset/problem/1807/F
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,xo,yo,x1,yy1;
string s;

void solve(){
    cin>>n>>m>>xo>>yo>>x1>>yy1>>s;
    LL x=xo,y=yo,ans=0;
    LL dx=s[0]=='U'?-1:1;
    LL dy=s[1]=='L'?-1:1;
    set<tuple<LL,LL,LL,LL>> st;
    while(1){
        if(x==x1&&y==yy1){
            cout<<ans<<qp;
            return;
        }
        if(st.count({x,y,dx,dy})){
            cout<<-1<<qp;
            return;
        }
        st.insert({x,y,dx,dy});

        bool f=0;
        if(x+dx<1||x+dx>n){
            dx=-dx;
            f=1;
        }
        if(y+dy<1||y+dy>m){
            dy=-dy;
            f=1;
        }
        ans+=f;
        x+=dx,y+=dy;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}