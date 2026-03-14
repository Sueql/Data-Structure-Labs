#include<iostream>
#define Maxnum 5000
using namespace std;
int flag;
class State
{
    public:
        int F,S,V,W;    //以F,S,V,W分别代表农夫、羊、白菜、狼，以0表示在南岸，1表示在北岸
        State(){};
        State(int f,int s,int v,int w)
        {
            F=f;S=s;V=v;W=w;
        }
        bool operator==(State x)
        {
            if( this->F!=x.F || this->S!=x.S || this->V!=x.V || this->W!=x.W )
                return 0;
            return 1;   
        }
};
State rec[Maxnum];
int vis[2][2][2][2];
bool can(State now)
{
    if(now.F==0)
    {
        if( (now.S==1 && now.V==1) || (now.W==1 && now.S==1) )
            return 0;
    }
    if(now.F==1)
    {
        if( (now.S==0 && now.V==0) || (now.W==0 && now.S==0) )
            return 0;
    }       
    return 1;
}
void dfs(int step,State now)
{
    int u = vis[now.F][now.S][now.V][now.W];
    if(can(now)==0 || flag!=0 || u==1)       //不合法的情况
        return;
    vis[now.F][now.S][now.V][now.W]=1;
    State fin(1,1,1,1);
    rec[step]=now;
    if(now==fin)
    {
        flag=step;
        return;
    }
    if(now.F==0)
    {
        State tmp;
        tmp=now;
        tmp.F=1;
        if(tmp.S==0)
        {
            tmp.S=1;
            dfs(step+1,tmp);
            tmp.S=0;
        }
        if(tmp.V==0)
        {
            tmp.V=1;
            dfs(step+1,tmp);
            tmp.V=0;
        }
        if(tmp.W==0)
        {
            tmp.W=1;
            dfs(step+1,tmp);
            tmp.W=0;
        }       
        dfs(step+1,tmp); 
    }
    if(now.F==1)
    {
        State tmp;
        tmp=now;
        tmp.F=0;
        if(tmp.S==1)
        {
            tmp.S=0;
            dfs(step+1,tmp);
            tmp.S=1;
        }
        if(tmp.V==1)
        {
            tmp.V=0;
            dfs(step+1,tmp);
            tmp.V=1;
        }
        if(tmp.W==1)
        {
            tmp.W=0;
            dfs(step+1,tmp);
            tmp.W=1;
        }        
        dfs(step+1,tmp);
    }
}
int main()
{
    flag=0;
    State s(0,0,0,0);
    dfs(1,s);
    for(int i=1;i<flag;i++)
    {
        string s1=rec[i].F==0? "南":"北";
        string s2=rec[i].S==0? "南":"北";
        string s3=rec[i].V==0? "南":"北";
        string s4=rec[i].W==0? "南":"北";
        cout<<"农夫在"<<s1<<"岸  ";
        cout<<"羊在"<<s2<<"岸  ";
        cout<<"白菜在"<<s3<<"岸  ";
        cout<<"狼在"<<s4<<"岸  ";
        cout<<endl;         
    }
    cout<<"农夫、羊、白菜、狼全部到达北岸"<<endl;
    return 0;
}
