#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=1e5+5;

int n,m;
int a[N];

int main(){
    cin>>n>>m;

    int ret=0;
    for(int i=1;i<=n;i++){
        int x;cin>>x;
        if(abs(x-m) == 1 || abs(x-m) == 2){
            ret++;
        } else if (x==m){
            ret+=2;
        } else {
            continue;
        }
    }
    cout<<ret;
}