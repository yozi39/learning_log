#include<bits/stdc++.h>
using namespace std;

enum State{
    NONE,READY_P_PRE,RUN_P_PRE,WAIT_P_UP,READY_P_PROC,RUN_P_PROC,WAIT_P_DOWN,
    READY_P_POST,RUN_P_POST,READY_D_PRE,RUN_D_PRE,WAIT_D_UP,
    READY_D_PROC,RUN_D_PROC,WAIT_D_DOWN,READY_D_POST,RUN_D_POST,DONE
};
enum Type{P_PRE,P_PROC,P_POST,D_PRE,D_PROC,D_POST};

struct Request{
    int lin=0,c=-1,p=0,st=NONE;
};
struct Job{
    int tp,id;
};
struct Answer{
    int tp,id,c=-1,ls=0,le=0;
};

int K,layers,nxt;
bool edgeBusy;
vector<char> cloudBusy;
vector<Request> a;
deque<Job> edgeQ;
vector<deque<Job>> cloudQ;

void ensure(int id){
    if(id>=(int)a.size())a.resize(id+1);
}
bool valid(const Job &x,int c=-1){
    if(x.id<0 || x.id>=(int)a.size())return false;
    int st=a[x.id].st;
    if(x.tp==P_PRE)return st==READY_P_PRE;
    if(x.tp==P_PROC)return st==READY_P_PROC && a[x.id].c==c;
    if(x.tp==P_POST)return st==READY_P_POST;
    if(x.tp==D_PRE)return st==READY_D_PRE;
    if(x.tp==D_PROC)return st==READY_D_PROC && a[x.id].c==c;
    return st==READY_D_POST;
}
void pushEdge(int tp,int id){
    edgeQ.push_back({tp,id});
}
void pushCloud(int tp,int id){
    cloudQ[a[id].c].push_back({tp,id});
}
void freeServer(const string &s){
    if(s=="E")edgeBusy=false;
    else{
        int c=stoi(s.substr(1));
        if(0<=c && c<K)cloudBusy[c]=false;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double S,lat,bw,slo1,slo2,tpUB,tpBase,distBase,wtp,wc;
    int bytes;
    if(!(cin>>K>>S>>lat>>bw>>bytes>>layers))return 0;
    cin>>slo1>>slo2>>tpUB>>tpBase>>distBase>>wtp>>wc;
    int N;cin>>N;
    for(int i=0;i<N;i++){
        int batch;double t[6];
        cin>>batch;
        for(double &x:t)cin>>x;
    }

    cloudBusy.assign(K,false);
    cloudQ.resize(K);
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
                a[id].p=0;
                a[id].st=READY_P_PRE;
                pushEdge(P_PRE,id);
            }else if(ev=="FIN"){
                int id;cin>>id;
                ensure(id);
                a[id].st=DONE;
            }else if(ev=="XDN"){
                string dir,kind;int c,m;long long sz;
                cin>>dir>>c>>sz>>kind>>m;
                vector<int> ids(m);
                for(int &id:ids)cin>>id;
                for(int id:ids){
                    ensure(id);
                    if(a[id].st==DONE)continue;
                    if(kind=="PRE" && dir=="UP"){
                        a[id].st=READY_P_PROC;
                        pushCloud(P_PROC,id);
                    }else if(kind=="PRE"){
                        a[id].st=READY_P_POST;
                        pushEdge(P_POST,id);
                    }else if(dir=="UP"){
                        a[id].st=READY_D_PROC;
                        pushCloud(D_PROC,id);
                    }else{
                        a[id].st=READY_D_POST;
                        pushEdge(D_POST,id);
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
                            a[id].p=le;
                            if(le==layers)a[id].st=WAIT_P_DOWN;
                            else{
                                a[id].st=READY_P_PROC;
                                pushCloud(P_PROC,id);
                            }
                        }
                    }else{
                        int c,id;cin>>c>>id>>dur;
                        ensure(id);
                        if(a[id].st!=DONE){
                            if(step=="PRE")a[id].st=WAIT_P_UP;
                            else{
                                a[id].st=READY_D_PRE;
                                pushEdge(D_PRE,id);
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
                            pushEdge(D_PRE,id);
                        }
                    }
                }
                freeServer(server);
            }
        }

        vector<Answer> ans;
        if(!edgeBusy){
            while(!edgeQ.empty() && !valid(edgeQ.front()))edgeQ.pop_front();
            if(!edgeQ.empty()){
                Job x=edgeQ.front();edgeQ.pop_front();
                Request &r=a[x.id];
                if(x.tp==P_PRE){
                    r.c=nxt++%K;
                    r.st=RUN_P_PRE;
                    ans.push_back({P_PRE,x.id,r.c});
                }else if(x.tp==P_POST){
                    r.st=RUN_P_POST;
                    ans.push_back({P_POST,x.id,r.c});
                }else if(x.tp==D_PRE){
                    r.st=RUN_D_PRE;
                    ans.push_back({D_PRE,x.id});
                }else{
                    r.st=RUN_D_POST;
                    ans.push_back({D_POST,x.id});
                }
                edgeBusy=true;
            }
        }
        for(int c=0;c<K;c++){
            if(cloudBusy[c])continue;
            while(!cloudQ[c].empty() && !valid(cloudQ[c].front(),c))cloudQ[c].pop_front();
            if(cloudQ[c].empty())continue;
            Job x=cloudQ[c].front();cloudQ[c].pop_front();
            Request &r=a[x.id];
            if(x.tp==P_PROC){
                int ls=r.p;
                r.st=RUN_P_PROC;
                ans.push_back({P_PROC,x.id,c,ls,layers});
            }else{
                r.st=RUN_D_PROC;
                ans.push_back({D_PROC,x.id,c});
            }
            cloudBusy[c]=true;
        }

        cout<<ans.size()<<'\n';
        for(auto x:ans){
            if(x.tp==P_PRE)cout<<"E P PRE "<<x.c<<' '<<x.id<<'\n';
            else if(x.tp==P_PROC)cout<<'C'<<x.c<<" P PROC "<<x.ls<<' '<<x.le<<' '<<x.c<<' '<<x.id<<'\n';
            else if(x.tp==P_POST)cout<<"E P POST "<<x.c<<' '<<x.id<<'\n';
            else if(x.tp==D_PRE)cout<<"E D PRE -1 1 "<<x.id<<'\n';
            else if(x.tp==D_PROC)cout<<'C'<<x.c<<" D PROC "<<x.c<<" 1 "<<x.id<<'\n';
            else cout<<"E D POST -1 1 "<<x.id<<'\n';
        }
        cout.flush();
    }
    return 0;
}
