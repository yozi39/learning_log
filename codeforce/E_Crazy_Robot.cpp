#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f,
dx[]={0,0,1,-1},
dy[]={1,-1,0,0};

int n,m;
PII s;
vector<vector<char>> pan,ret;

void bfs(PII s){
    queue<PII> q;
    q.push(s);

    while(!q.empty()){
        int x=q.front().first, y=q.front().second;
        q.pop();

        for(int d=0;d<4;d++){
            int nx = x+dx[d], ny = y+dy[d];
            if(ret[nx][ny] != '.') continue;

            int deg = 0;
            for(int e=0;e<4;e++)
                if(ret[nx+dx[e]][ny+dy[e]] == '.') deg++;

            if(deg <= 1){
                ret[nx][ny] = '+';
                q.push({nx,ny});
            }
        }
    }
}

void solve(){
    cin>>n>>m;
    pan.assign(n+2,vector<char>(m+2,'#')); 
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>pan[i][j];
            if(pan[i][j] == 'L')s={i,j};
        }
    }
    ret = pan;

    bfs(s);

    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cout<<ret[i][j];
        }
        cout<<qp;
    }
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}