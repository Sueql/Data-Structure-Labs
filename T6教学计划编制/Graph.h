#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstdlib>
#include<vector>
#include<queue>
#include<cmath>
#define Maxnum 1000
using namespace std;

class ClassGraph
{
private:    
    int num;                    //课程数
    int term_num;               //学期数
    int limit_credit;           //学分上限
    int level[Maxnum];          //课程层数
    int credit[Maxnum];         //课程学分
    int indegree[Maxnum];       //入度
    int topList[Maxnum];         //拓扑序排列
    int topNum[Maxnum];         //拓扑序
    string name[Maxnum];        //课程名
    vector<int> edge[Maxnum];   //邻接表
    
public:
    ClassGraph(){}
    ClassGraph(int n,int t,int l,int *cd,string *s);
    ~ClassGraph();
    void AddEdge(int u,int v);   //u->v
    void TopSort();
    void dfs(int t,int depth);
    void Solve1();  //策略1
    void Solve2();  //策略2
};

ClassGraph::ClassGraph(int n,int t,int l,int *cd,string *s)
{
    num=n;
    term_num=t;
    limit_credit=l;
    for(int i=1;i<=num;i++)
    {
        credit[i]=cd[i];
        topList[i]=i;
        level[i]=0;
        indegree[i]=0;
    }
    for(int i=1;i<=num;i++)
        name[i]=s[i];
}
ClassGraph::~ClassGraph()
{

}

//加边
void ClassGraph::AddEdge(int u,int v)
{
    indegree[v]++;
    edge[u].push_back(v);
}
void ClassGraph::TopSort()
{
    queue<int> q;
    int cnt=0;
    for(int i=1;i<=num;i++)
        if(indegree[i]==0)
            q.push(i);
    
    while(!q.empty())
    {
        int v = q.front();
        q.pop();
        topNum[v] = ++cnt;
        int len=edge[v].size();
        for(int i=0;i<len;i++)
        {
            int w=edge[v][i];
            if( --indegree[w] == 0)
                q.push(w);
        }
    }

    if(cnt!=num)
    {
        cout<<"先序关系中存在环"<<endl;
        return;
    }

    for(int i=1;i<=num;i++)
    {
        for(int j=1;j<=num;j++)
        {
            if(topNum[j]==i)
            {
                topList[i]=j;
                break;    
            }
        }
        // cout<<topList[i]<<' ';
        dfs(topList[i],1);
    }
    // for(int i=1;i<=num;i++)
    //     cout<<level[i]<<' ';
    
}
void ClassGraph::dfs(int t,int depth)
{
    if(depth < level[t])
        return;
    int len=edge[t].size();
    level[t]=depth;
    for(int i=0;i<len;i++)
    {
        int u=edge[t][i];
        dfs(u,depth+1);
    }
}

void ClassGraph::Solve1()   //各学期中的学习负担尽量均匀
{
    cout<<endl<<"The burden of study in each semester is as even as possible"<<endl;
    int average = ceil(num/term_num);
    int dep=1;  //当前学期在学的层数
    int now=1;  //当前学到第几门课
    for(int i=1;i<=term_num;i++)
    {
        cout<<"Term "<<i<<" course : ";
        int sum=0;  //学分总和
        int cnt=0;
        while(now<=num && cnt<average)
        {   
            int u = topList[now];
            if(sum+credit[u]>limit_credit)
                break;  
            if(cnt==0)
                dep=level[u];
            if(level[u]>dep)
                break;
            cnt++;
            sum+=credit[u];
            
            cout<<name[u]<<" ";
            now++;
        }
        cout<<"  total credit:"<<sum<<endl;
    }
}

void ClassGraph::Solve2()   //尽可能地集中在前几个学期
{
    cout<<endl<<"Focus on the first few semesters as much as possible"<<endl;
    int dep=1;  //当前学期在学的层数
    int now=1;  //当前学到第几门课
    for(int i=1;i<=term_num;i++)
    {
        cout<<"Term "<<i<<" course : ";
        int sum=0;  //学分总和
        int cnt=0;
        while(now<=num)
        {   
            int u = topList[now];
            if(sum+credit[u]>limit_credit)
                break;  
            if(cnt==0)
                dep=level[u];
            if(level[u]>dep)
                break;
            cnt++;
            sum+=credit[u];
            
            cout<<name[u]<<" ";
            now++;
        }
        cout<<"  total credit:"<<sum<<endl;
    }
}
