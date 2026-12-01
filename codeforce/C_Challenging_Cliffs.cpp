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
struct node{
    LL n;
    int id;
}h[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>h[i].n;
        h[i].id = i;
    }

    sort(h+1,h+1+n,[](node& a,node& b){
        return a.n<b.n;
    });

    if(n==2){
        cout<<h[1].n<<' '<<h[2].n<<qp;
        return;
    }

    int diff = INF,p = 0;
    for(int i=2;i<=n;i++){
        if(h[i].n-h[i-1].n < diff){
            diff = h[i].n-h[i-1].n;
            p = i;
        }
    }
    for(int i=p;i<=n;i++)cout<<h[i].n<<' ';
    for(int i=1;i<p;i++)cout<<h[i].n<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}