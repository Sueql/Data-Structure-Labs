#include<iostream>
#include<string>
#include<cmath>
#include<cstdio>
#include<cstdlib>
#include<map>
#define Maxnum 100
using namespace std;
int num,grade_num;
string grade_name[Maxnum];
class Student
{
    public:
        string ID;
        string Name;
        double Grade[Maxnum];
        double Average;
        Student(){}
        Student(string id,string name,double *grade)
        {
            ID=id;
            Name=name;
            for(int i=1;i<=grade_num;i++)
            {
                Grade[i]=grade[i];
                Average+=Grade[i];
            }
            Average = Average/grade_num;
        }


}Students[Maxnum];      //学生列表
map< pair<string,string> ,int> Index;  
bool cmp(Student x,Student y,int id)
{
    return x.Grade[id]<y.Grade[id];
}
void merge(Student arr[],int l,int r,int id)
{
    int mid=(l+r)>>1;
    Student *a=new Student[num+1];
    for(int k=l;k<=r;k++)
        a[k]=arr[k];
    int i=l,j=mid+1;
    for(int k=l;k<=r;k++)
    {
        if(i>mid)
        {
            arr[k]=a[j];
            j++;
        }
        else if(j>r)
        {
            arr[k]=a[i];
            i++;
        }
        else if( cmp(a[i],a[j],id) )
        {
            arr[k]=a[i];
            i++;
        }
        else
        {
            arr[k]=a[j];
            j++;
        }
    }
}
void merge_sort(Student arr[],int l,int r,int id)
{
    if(l>=r)
        return;
    int mid=(l+r)>>1;
    merge_sort(arr,l,mid,id);
    merge_sort(arr,mid+1,r,id);
    merge(arr,l,r,id);
}
void Sort()
{
    for(int i=1;i<=grade_num;i++)
    {
        cout<<endl<<"students sort by "+grade_name[i]+":"<<endl;
        Student *tmp=new Student[num+1];
        for(int k=1;k<=num;k++)
            tmp[k]=Students[k];
        merge_sort(tmp,1,num,i);
        for(int j=1;j<=num;j++)
        {
            cout<<tmp[j].ID<<"  "<<tmp[j].Name<<"  "<<tmp[j].Grade[i]<<endl;
        }
    }
}
int main()
{
    freopen("input.dat","r",stdin);
    freopen("output.dat","w",stdout);
    cin>>num>>grade_num;
    for(int i=1;i<=grade_num;i++)
        cin>>grade_name[i];
    for(int i=1;i<=num;i++)
    {
        string id,name;
        double grade[Maxnum];
        cin>>id>>name;
        for(int j=1;j<=grade_num;j++)
            cin>>grade[j];
        Student tmp(id,name,grade);
        Students[i]=tmp;
        pair<string,string> s(id,name);
        Index[s]=i;
    }
    Sort();
    cout<<endl<<"Average grade of students:"<<endl;
    for(int i=1;i<=num;i++)
    {
        cout<<Students[i].ID<<"  "<<Students[i].Name<<"  "<<Students[i].Average<<endl;
    }
    for(int i=1;i<=grade_num;i++)
    {
        int sum=0;
        for(int j=1;j<=num;j++)
        {
            sum+=Students[j].Grade[i];
        }
        double tmp=(double)sum/(double)num;
        cout<<endl<<"the average grade of course\""+grade_name[i]+"\" is "<<tmp;
    }
    string id,name;
    cin>>id>>name;
    pair<string,string> tmp(id,name);
    int idx=Index[tmp];
    cout<<"\n\nThe result of search is: ";
    cout<<Students[idx].ID<<" "<<Students[idx].Name<<" ";
    for(int i=1;i<=grade_num;i++)
    {
        cout<<grade_name[i]<<":"<<Students[idx].Grade[i]<<"  ";
    }
    freopen("CON", "w", stdout);
    cout.clear();
    cout<<"the details has saved in file \"output.dat\""<<endl;
}
