#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

// ============ 状态与类型 ============
enum State{ NONE,READY_P_PRE,RUN_P_PRE,WAIT_P_UP,READY_P_PROC,RUN_P_PROC,WAIT_P_DOWN,
            READY_P_POST,RUN_P_POST,READY_D_PRE,RUN_D_PRE,WAIT_D_UP,
            READY_D_PROC,RUN_D_PROC,WAIT_D_DOWN,READY_D_POST,RUN_D_POST,DONE };
enum Kind{ P_PRE,P_PROC,P_POST,D_PRE,D_PROC,D_POST };

struct Request{ int lin=0,c=-1,st=NONE; };

struct Answer{
    int tp,c=-1,ls=0,le=0;
    vector<int> ids;
};

// ============ 全局 ============
int K,layers;
bool edgeBusy;
vector<char> cloudBusy;
vector<int> cloudCnt;
vector<Request> a;
struct EdgeJob{ int tp,id; };
deque<EdgeJob> edgeQ;                            // 边缘 FIFO(与 v00 相同顺序)
vector<deque<int>> qPPROC,qDPROC;                // 每台云:输入阶段 PROC / 输出阶段 PROC
vector<pair<int,array<double,6>>> tab;

void ensure(int id){
    if(id>=(int)a.size())a.resize(id+1);
}

double durOf(int step,int m){
    if(tab.empty())return 0;
    int n=(int)tab.size();
    if(m<=tab[0].first)return tab[0].second[step];
    if(m>=tab[n-1].first)return tab[n-1].second[step];
    for(int i=0;i+1<n;i++){
        if(m>=tab[i].first&&m<=tab[i+1].first){
            double x1=tab[i].first,x2=tab[i+1].first;
            double y1=tab[i].second[step],y2=tab[i+1].second[step];
            return y1+(y2-y1)*(m-x1)/(x2-x1);
        }
    }
    return tab[n-1].second[step];
}

int pickCloud(){
    int best=0,bestCnt=INT_MAX;
    for(int c=0;c<K;c++){
        int cnt=cloudCnt[c]+(cloudBusy[c]?1:0);
        if(cnt<bestCnt){bestCnt=cnt;best=c;}
    }
    return best;
}

// ============ 每帧调度: FIFO(同 v00)+ 相邻同类合并 ============
vector<Answer> schedule(){
    vector<Answer> ans;

        if(!edgeBusy){
        // priority: P_POST > D_PRE > D_POST > P_PRE, FIFO within kind, D grouped
        const int PRIO[4]={P_POST,D_PRE,D_POST,P_PRE};
        for(int pi=0;pi<4&&!edgeBusy;pi++){
            int tp=PRIO[pi];
            if(tp==D_PRE||tp==D_POST){
                vector<int> g;
                for(auto it=edgeQ.begin();it!=edgeQ.end();){
                    if(it->tp!=tp){++it;continue;}
                    int need=(tp==D_PRE?READY_D_PRE:READY_D_POST);
                    if(a[it->id].st!=need){it=edgeQ.erase(it);continue;}
                    g.push_back(it->id);
                    it=edgeQ.erase(it);
                }
                if(!g.empty()){
                    for(int id:g)a[id].st=(tp==D_PRE?RUN_D_PRE:RUN_D_POST);
                    ans.push_back({tp,-1,0,0,g});
                    edgeBusy=true;
                }
            }else if(tp==P_PRE){
                for(auto it=edgeQ.begin();it!=edgeQ.end();){
                    if(it->tp!=tp){++it;continue;}
                    if(a[it->id].st!=READY_P_PRE){it=edgeQ.erase(it);continue;}
                    int c=pickCloud();
                    a[it->id].c=c;
                    cloudCnt[c]++;
                    a[it->id].st=RUN_P_PRE;
                    ans.push_back({P_PRE,c,0,0,{it->id}});
                    edgeQ.erase(it);
                    edgeBusy=true;
                    break;
                }
            }else{
                for(auto it=edgeQ.begin();it!=edgeQ.end();){
                    if(it->tp!=tp){++it;continue;}
                    if(a[it->id].st!=READY_P_POST){it=edgeQ.erase(it);continue;}
                    a[it->id].st=RUN_P_POST;
                    ans.push_back({P_POST,a[it->id].c,0,0,{it->id}});
                    edgeQ.erase(it);
                    edgeBusy=true;
                    break;
                }
            }
        }
    }
    for(int c=0;c<K;c++){
        if(cloudBusy[c])continue;
        vector<int> g;
        while(!qDPROC[c].empty()){
            int id=qDPROC[c].front();
            if(a[id].st!=READY_D_PROC||a[id].c!=c){qDPROC[c].pop_front();continue;}
            g.push_back(id);qDPROC[c].pop_front();
        }
        if(!g.empty()){
            for(int id:g)a[id].st=RUN_D_PROC;
            ans.push_back({D_PROC,c,0,0,g});
            cloudBusy[c]=true;
            continue;
        }
        while(!qPPROC[c].empty()){
            int id=qPPROC[c].front();
            if(a[id].st!=READY_P_PROC||a[id].c!=c){qPPROC[c].pop_front();continue;}
            qPPROC[c].pop_front();
            a[id].st=RUN_P_PROC;
            ans.push_back({P_PROC,c,0,layers,{id}});
            cloudBusy[c]=true;
            break;
        }
    }
    return ans;
}

void printAns(const vector<Answer>& ans){
    cout<<ans.size()<<'\n';
    for(auto &x:ans){
        if(x.tp==P_PRE) cout<<"E P PRE "<<x.c<<' '<<x.ids[0]<<'\n';
        else if(x.tp==P_PROC) cout<<'C'<<x.c<<" P PROC "<<x.ls<<' '<<x.le<<' '<<x.c<<' '<<x.ids[0]<<'\n';
        else if(x.tp==P_POST) cout<<"E P POST "<<x.c<<' '<<x.ids[0]<<'\n';
        else if(x.tp==D_PRE){
            cout<<"E D PRE -1 "<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }else if(x.tp==D_PROC){
            cout<<'C'<<x.c<<" D PROC "<<x.c<<' '<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }else{
            cout<<"E D POST -1 "<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }
    }
    cout.flush();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double S,lat,bw,slo1,slo2,tpUB,tpBase,distBase,wtp,wc;
    int bytes;
    if(!(cin>>K>>S>>lat>>bw>>bytes>>layers))return 0;
    cin>>slo1>>slo2>>tpUB>>tpBase>>distBase>>wtp>>wc;
    int N;cin>>N;
    tab.resize(N);
    for(int i=0;i<N;i++){
        cin>>tab[i].first;
        for(int j=0;j<6;j++)cin>>tab[i].second[j];
    }
    sort(tab.begin(),tab.end());

    cloudBusy.assign(K,false);
    cloudCnt.assign(K,0);
    qPPROC.resize(K);
    qDPROC.resize(K);

    string head;
    while(cin>>head){
        if(head=="END")break;
        int e;cin>>e;
        for(int z=0;z<e;z++){
            string ev;cin>>ev;
            if(ev=="ARR"){
                int id,lin;cin>>id>>lin;
                ensure(id);
                a[id].lin=lin;
                a[id].st=READY_P_PRE;
                edgeQ.push_back({P_PRE,id});
            }else if(ev=="FIN"){
                int id;cin>>id;
                ensure(id);
                if(a[id].c>=0&&a[id].c<K)cloudCnt[a[id].c]--;
                a[id].st=DONE;
            }else if(ev=="XDN"){
                string dir,kind;int c,m;LL sz;
                cin>>dir>>c>>sz>>kind>>m;
                vector<int> ids(m);
                for(int &id:ids)cin>>id;
                for(int id:ids){
                    ensure(id);
                    if(a[id].st==DONE)continue;
                    if(a[id].c<0)continue;
                    if(kind=="PRE"&&dir=="UP"){
                        a[id].st=READY_P_PROC;
                        qPPROC[a[id].c].push_back(id);
                    }else if(kind=="PRE"){
                        a[id].st=READY_P_POST;
                        edgeQ.push_back({P_POST,id});
                    }else if(dir=="UP"){
                        a[id].st=READY_D_PROC;
                        qDPROC[a[id].c].push_back(id);
                    }else{
                        a[id].st=READY_D_POST;
                        edgeQ.push_back({D_POST,id});
                    }
                }
            }else if(ev=="TDN"){
                string server,phase,step;double dur;
                cin>>server>>phase>>step;
                if(phase=="P"){
                    if(step=="PROC"){
                        int ls,le,c,id;
                        cin>>ls>>le>>c>>id>>dur;
                        ensure(id);
                        if(a[id].st!=DONE){
                            if(le>=layers)a[id].st=WAIT_P_DOWN;
                            else{
                                a[id].st=READY_P_PROC;
                                qPPROC[c].push_back(id);
                            }
                        }
                    }else{
                        int c,id;cin>>c>>id>>dur;
                        ensure(id);
                        if(a[id].st!=DONE){
                            if(step=="PRE")a[id].st=WAIT_P_UP;
                            else{
                                a[id].st=READY_D_PRE;
                                edgeQ.push_back({D_PRE,id});
                            }
                        }
                    }
                }else{
                    int c,m;
                    cin>>c>>m;
                    vector<int> ids(m);
                    for(int &id:ids)cin>>id;
                    cin>>dur;
                    for(int id:ids){
                        ensure(id);
                        if(a[id].st==DONE)continue;
                        if(step=="PRE")a[id].st=WAIT_D_UP;
                        else if(step=="PROC")a[id].st=WAIT_D_DOWN;
                        else{
                            a[id].st=READY_D_PRE;
                            edgeQ.push_back({D_PRE,id});
                        }
                    }
                }
                if(server=="E")edgeBusy=false;
                else{
                    int cc=stoi(server.substr(1));
                    if(0<=cc&&cc<K)cloudBusy[cc]=false;
                }
            }
        }
        vector<Answer> ans=schedule();
        printAns(ans);
    }
    return 0;
}
