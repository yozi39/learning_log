#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

LL n,m,k;

int main(){
    cin>>n>>m>>k;
    cout<<max((m*k+n-1)/n,k);
}