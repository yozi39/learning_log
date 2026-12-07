// https://codeforces.com/problemset/problem/1902/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
string s[N];
int tree[N][26];
LL p[N],e[N];
int idx;

void insert(string s){
    int cur = 0;
    p[cur]++;
    for(auto ch:s){
        int path = ch-'a';
        if(!tree[cur][path])tree[cur][path] = ++idx;
        cur = tree[cur][path];
        p[cur]++;
    }
    e[cur]++;
}

LL find(string s){
    int cur = 0;
    LL res = 0;
    for(int i=(int)s.size()-1;i>=0;i--){
        int path = s[i]-'a';
        if(!tree[cur][path])break;
        cur = tree[cur][path];
        res += p[cur];
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    LL del=0,sum=0;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        sum += s[i].size();
        insert(s[i]);
    }
    for(int i=1;i<=n;i++) del += find(s[i]);

    cout<<2*n*sum-2*del<<qp;
}