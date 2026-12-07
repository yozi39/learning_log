// https://www.luogu.com.cn/problem/CF1538D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5,M=40000;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL a,b,k;

bool st[N];
LL f[N],cnt;
void get_prime(){
    for(LL i=2;i<=M;i++){
        if(!st[i])f[++cnt]=i;
        for(LL j=1;f[j]>0 && i*f[j]<=M;j++){
            st[i*f[j]]=true;
            if(i%f[j]==0)break;
        }
    }
}

void solve(){
    cin>>a>>b>>k;

    if(k==1){
        if(a!=b && (a%b==0 || b%a==0)) cout<<"YES\n";
        else cout<<"NO\n";
        return;
    }

    LL num = 0,pos = 1;
    while(f[pos]*f[pos]<=a){
        if(a%f[pos] == 0){
            a/=f[pos];
            num++;
        }
        else pos++;
    }
    if(a>1) num++;

    pos = 1;
    while(f[pos]*f[pos]<=b){
        if(b%f[pos] == 0){
            b/=f[pos];
            num++;
        }
        else pos++;
    }
    if(b>1) num++;

    if(k<=num) cout<<"YES\n";
    else cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    get_prime();
    int t;cin>>t;
    while(t--)solve();
}