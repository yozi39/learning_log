#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 105 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],p[N],ret[N];

bool check(int x){
    for(int j=2;j*j<=x;j++){
        if(x%j==0)return true;
    }
    return false;
}

void solve(){
    for(n=1;n<=10;n++){
        for(int i=1;i<=n;i++){
            a[i] = i;
        }

        bool found = false;
        do{
            bool flag = true;
            for(int i=1;i<=n;i++){
                if(!check(i*a[i])){
                    flag = false;
                    break;
                }
            }

            if(flag){
                for(int i=1;i<=n;i++){
                    ret[i] = a[i];
                }
                found = true;
                break;
            }
        }while(next_permutation(a+1,a+1+n));

        cout<<"n="<<n<<": ";
        if(!found){
            cout<<-1<<qp;
            continue;
        }

        for(int i=1;i<=n;i++){
            cout<<ret[i]<<' ';
        }
        cout<<qp;
    }
}