#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

int n;
string s;
LL ret;

void solve(){
    cin>>n>>s;
    int m = 0;
    for(int i=0;i<n;i++)if(s[i]=='*')m++;

    int pos = -1,k = 0;
    for(int i=0;i<n;i++){
        if(s[i]=='*'){
            k++;
            if(k==(m+1)/2){pos = i;break;}
        }
    }

    LL sum = 0;ret = 0;
    for(int i=0;i<pos;i++){
        if(s[i]=='*')sum++;
        else ret += sum;
    }

    sum = 0;
    for(int i=n-1;i>pos;i--){
        if(s[i]=='*')sum++;
        else ret += sum;
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}