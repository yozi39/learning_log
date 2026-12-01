// https://codeforces.com/problemset/problem/1696/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
LL a[N],b[N];
vector<PLL> sa,sb;

void solve(){
    cin>>n>>m;
    sa.clear();sb.clear();
    for(int i=1;i<=n;i++)cin>>a[i];
    LL k;cin>>k;
    for(int i=1;i<=k;i++)cin>>b[i];

    for(int i=1;i<=n;i++){
        LL sum = 1;
        LL t = a[i];
        while(t%m == 0){
            sum*=m;
            t/=m;
        }
        
        if(sa.empty())sa.push_back({t,sum});
        else if(sa.back().first == t)sa.back().second+=sum;
        else sa.push_back({t,sum});
    }
    
    for(int i=1;i<=k;i++){
        LL sum = 1;
        LL t = b[i];
        while(t%m == 0){
            sum*=m;
            t/=m;
        }
        
        if(sb.empty())sb.push_back({t,sum});
        else if(sb.back().first == t)sb.back().second+=sum;
        else sb.push_back({t,sum});
    }

    if(sa.size() == sb.size()){
        for(int i = 0;i<sa.size();i++){
            if(sa[i].first != sb[i].first || sa[i].second != sb[i].second){
                cout<<"NO\n";
                return;
            }
        }
        cout<<"YES\n";
    } else {
        cout<<"NO\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}