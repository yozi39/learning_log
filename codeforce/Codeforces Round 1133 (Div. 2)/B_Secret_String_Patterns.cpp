#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
int ask(int l,int r){
    cout<<"? "<<l<<' '<<r<<endl;
    int x;cin>>x;
    if(x==-1)exit(0);
    return x;
}

void solve(){
    int n;cin>>n;
    int ret = ask(1,n);
    if(ret==0 || ret==n){
        cout<<"! NO"<<endl;
        return;
    }

    int nret = ask(ret+1,n);
    cout<<(nret==0? "! NO":"! YES")<<endl;
}

int main(){
    int t;cin>>t;
    while (t--)solve();
}