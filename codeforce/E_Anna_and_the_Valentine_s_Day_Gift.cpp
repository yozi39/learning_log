// https://codeforces.com/problemset/problem/1931/E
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
struct node{
    LL z,n;
}a[N];

void solve(){
    cin>>n>>m;
    LL b=0;
    
    for(int i=1;i<=n;i++){
        a[i].z = 0;
        cin>>a[i].n;
        LL t = a[i].n;
        while(t%10==0){a[i].z++;t/=10;} 
        t = a[i].n;
        while(t>9){b++;t/=10;}
        b++;
    }

    sort(a+1,a+1+n,[](node& a,node& b){
        return a.z>b.z;
    });

    LL subz = 0;
    for(int i=1;i<=n;i+=2){
        subz += a[i].z;
    }

    if(b-subz>m)cout<<"Sasha\n";
    else cout<<"Anna\n";
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}