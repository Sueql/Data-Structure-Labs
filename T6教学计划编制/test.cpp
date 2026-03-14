#include"Graph.h"
#include<stdio.h>
int main()
{
    freopen("1.in","r",stdin);
    int n,l,t;
    string s[Maxnum];
    int cd[Maxnum];
    cout<<"input the number of terms:";
    cin>>t;
    cout<<"input the limit of credit:";
    cin>>l;
    cout<<"input the number of courses:";
    cin>>n;
    cout<<"input Course ID:"<<endl;
    for(int i=1;i<=n;i++)
    {
        cout<<"Course "<<i<<":";
        cin>>s[i];
    }
    cout<<endl<<"input courses credit(space separated):"<<endl;
    for(int i=1;i<=n;i++)
        cin>>cd[i];
    ClassGraph G(n,t,l,cd,s);
    cout<<endl<<"input the preorder relation(input u=0 to quit):"<<endl<<"input u v means u precedes v "<<endl;
    while(1)
    {
        int u,v;
        cin>>u;
        if(u==0)
            break;
        cin>>v;
        G.AddEdge(u,v);
    }
    G.TopSort();
    freopen("1.out","w",stdout);
    G.Solve1();
    G.Solve2();
    return 0;
}
