#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 55;

int n,cnt;
struct node{
    string l,r;
    LL num;
}op[N];
map<string,int> mp;

LL count_haha(string t){
    string s=" haha#"+t;
    vector<int> pi(s.size());
    LL ret=0;

    for(int i=2,j=0;i<(int)s.size();i++){
        while(j && s[j+1]!=s[i])j=pi[j];
        if(s[j+1]==s[i])j++;
        pi[i]=j;
        if(i>=6 && pi[i]==4)ret++;
    }
    return ret;
}

node make_node(string s,LL num){
    int len=s.size();
    return {
        s.substr(0,min(3,len)),
        s.substr(max(0,len-3)),
        num
    };
}

void solve(){
    mp.clear();
    cnt=0;
    cin>>n;

    int last=0;
    for(int i=1;i<=n;i++){
        string a,b,c;
        cin>>a>>b>>c;
        if(!mp.count(a))mp[a]=++cnt;
        last=mp[a];

        if(b==":="){
            op[last]=make_node(c,count_haha(c));
        }else{
            cin>>b>>b;

            node x=op[mp[c]],y=op[mp[b]],tmp;

            tmp.num=x.num+y.num+count_haha(x.r+y.l);

            string l=x.l+y.l,r=x.r+y.r;
            tmp.l=l.substr(0,min(3,(int)l.size()));
            tmp.r=r.substr(max(0,(int)r.size()-3));

            op[last]=tmp;
        }
    }

    cout<<op[last].num<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}