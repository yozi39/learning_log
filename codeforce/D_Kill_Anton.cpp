#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

string s;
map<char,int> mp;
LL cnt[N][N];
int seen[N];

void solve(){
    cin>>s;
    memset(cnt,0,sizeof cnt);
    memset(seen,0,sizeof seen);

    for(auto y:s){
        int v=mp[y];
        for(int x=1;x<=4;x++){
            if(x!=v)cnt[x][v]+=seen[x];
        }
        seen[v]++;
    }

    int p[5]={0,1,2,3,4},best[5];
    LL maxn=-1;

    do{
        LL sum=0;
        for(int i=1;i<=4;i++){
            for(int j=i+1;j<=4;j++){
                sum+=cnt[p[j]][p[i]];
            }
        }

        if(sum>maxn){
            maxn=sum;
            for(int i=1;i<=4;i++)best[i]=p[i];
        }
    }while(next_permutation(p+1,p+5));

    string ch=" ANOT"; // 编号1~4对应A、N、O、T
    for(int i=1;i<=4;i++){
        int x=best[i]; // 当前要输出哪种字母
        for(int j=0;j<seen[x];j++){
            cout<<ch[x];
        }
    }
    cout<<qp;
}

int main(){
    int t;cin>>t;
    mp['A'] = 1;mp['N']=2;mp['O']=3;mp['T']=4;
    while(t--)solve();
}