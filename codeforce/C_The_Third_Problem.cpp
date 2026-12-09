// https://codeforces.com/problemset/problem/1699/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5,MOD = 1e9+7;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
struct node
{
    LL id,n;
}a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i].n;
        a[i].id = i;
    }

    sort(a+1,a+1+n,[](node& x,node& y){
        return x.n<y.n;
    });

    LL ret = 1;
    LL l = a[1].id, r = a[1].id;
    for(int i=2;i<=n;i++){
        LL id = a[i].id, v = a[i].n;
        if(id<l) l = id;           
        else if(id>r) r = id;    
        else ret = ret*((r-l+1)-v)%MOD;
    }

    cout<<ret<<qp;
}

LL mex(int l,int r,LL arr[]){
    set<LL> mp;
    for(int i=l;i<=r;i++){
        mp.insert(arr[i]);
    }

    for(int i=0;i<=r-l+1;i++){
        if(!mp.count(i))return i;
    }
}

void tool(){
    for(int n=1;n<=6;n++){
        LL a[15],b[15];
        for(int i=0;i<n;i++)a[i]=i;

        do{
            LL ret=0;
            for(int i=0;i<n;i++)b[i]=i;
            for(int i=0;i<n;i++)cout<<a[i]<<' ';
            cout<<": ";

            do{
                bool ok=1;
                for(int l=0;l<n && ok;l++){
                    for(int r=l;r<n;r++){
                        if(mex(l,r,b)!=mex(l,r,a)){
                            ok=0;
                            break;
                        }
                    }
                }
                ret+=ok;
                if(ok){
                    cout<<qp;
                    for(int i=0;i<n;i++)cout<<b[i]<<' ';
                    
                }
            }while(next_permutation(b,b+n));

            cout<<qp<<"ans: "<<ret<<qp<<qp;

        }while(next_permutation(a,a+n));
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}