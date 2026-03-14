#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<map>
#define Maxnum 100
using namespace std;
int Map[Maxnum][Maxnum];
int n,m,flag;
int vis[Maxnum][Maxnum];
void dfs(int step,int x,int y,pair<int,int> *rec)
{
    if(Map[x][y]==1 || vis[x][y]==1 || flag==1)
        return;
    vis[x][y]=1;
    pair<int,int> tmp(x,y);
    rec[step]=tmp;
    if(x==n && y==m)
    {
        flag=1;
        cout<<"穿过迷宫的路径如下："<<endl;
        pair<int,int> now=rec[1];
        for(int i=2;i<=step;i++)
        {
            string s;
            if(rec[i].first==now.first-1)
                s="上";
            if(rec[i].first==now.first+1)
                s="下";
            if(rec[i].second==now.second-1)
                s="左";
            if(rec[i].second==now.second+1)
                s="右";
            cout<<"("<<now.first<<","<<now.second<<")--"+s+"->";
            now=rec[i];
        }
        cout<<"("<<n<<","<<m<<")";
        return;
    }
    if(x!=1)
    {
        int nx=x-1,ny=y;
        dfs(step+1,nx,ny,rec);
    }
    if(x!=n)
    {
        int nx=x+1,ny=y;
        dfs(step+1,nx,ny,rec);
    }
    if(y!=1)
    {
        int nx=x,ny=y-1;
        dfs(step+1,nx,ny,rec);
    }
    if(y!=m)
    {
        int nx=x,ny=y+1;
        dfs(step+1,nx,ny,rec);
    }
}
int main()
{
    freopen("map.in","r",stdin);
    pair<int,int> rec[Maxnum];
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            cin>>Map[i][j];
    dfs(1,1,1,rec);
    if(flag==0)
        cout<<"无通路";
    return 0;
}
