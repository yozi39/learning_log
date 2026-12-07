#include<bits/stdc++.h>
using namespace std;

const int N=505;
int n,in[N];bool st[N];
vector<int> edge[N];

void tuopu(){
    queue<int> q;
    for(int i=0;i<=500;i++){
        if(st[i] == true && !in[i])q.push(i);
    }

    int cnt=n;
    while(q.size()){
        int x=q.front();q.pop();

        for(auto y:edge[x]){
            in[y]--;
            if(st[y] == true && !in[y])q.push(y);
        }
    }

    int ret=0;
    for(int i=0;i<=500;i++){
        if(st[i]==true && in[i])ret++;
    }
    if(ret==0){
        cout<<"YES";
        return;
    }
    cout<<ret;
}

int main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        int a,b,c;cin>>a>>b;
        st[a]=true;
        for(int j=1;j<=b;j++){
            cin>>c;
            edge[a].push_back(c);
            in[c]++;
        }
    }

    tuopu();
}