#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

LL a,b,c,d;

int main(){
    cin>>a>>b>>c>>d;

    LL ret = 0;
    for(LL l,r=c;r<=d;r++){
        l = max(b,r-a+1);

        LL cnt = b-a+1;

        LL skip = min(cnt,max(0ll,l-c));
        l -= skip;
        cnt -= skip;

        LL num = min(cnt,l-b+1);
        LL first = c-l+1;
        ret += (first+first+num-1)*num/2;

        cnt -= num;
        ret += cnt*(c-b+1);
    }
    cout<<ret<<qp;
}