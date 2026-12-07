#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int main(){
    int T;cin>>T;
    while(T--){
        LL n,k;
        cin>>n>>k;
        if(k%2!=0){
            cout<<-1<<qp;
        } else {
            if(3 * k <= 4 * n){
                cout<<3<<qp;
            } else {
                cout<<-1<<qp;
            }
        }
    }
}