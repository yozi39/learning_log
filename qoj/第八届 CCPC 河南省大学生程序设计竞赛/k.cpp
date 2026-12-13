#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;

const int N = 1005,
dx[]={1,-1,0,0},
dy[]={0,0,1,-1};


int n,m;
int pan[N][N];

bool st[N][N];
bool bfs(PII s){
    queue<PII> q;
    q.push(s);
    st[s.first][s.second] = true;

    int color = pan[s.first][s.second];
    bool ok = true;

    while(q.size()){
        auto t = q.front();q.pop();
        int x = t.first,y = t.second;

        // 碰到边界就不是洞
        if(x==1 || x==n || y==1 || y==m)ok = false;

        for(int k=0;k<4;k++){
            int nx = x+dx[k],ny = y+dy[k];
            if(nx<1 || nx>n || ny<1 || ny>m)continue;
            if(st[nx][ny] || pan[nx][ny]!=color)continue;
            st[nx][ny] = true;
            q.push({nx,ny});
        }
    }
    return ok; // 这一块是否不碰边界；只在统计0时使用
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>pan[i][j];
        }
    }

    int cnt = 0,hole = 0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(st[i][j])continue;

            if(pan[i][j]==1){
                cnt++;
                bfs({i,j});
            } else {
                if(bfs({i,j}))hole++;
            }
        }
    }

    if(cnt==1 && hole==2)cout<<"This is eight.\n";
    else cout<<"I don't know what this number is.\n";
}