#include<iostream>
using namespace std;

int parent[10000];
int rnk[10000];
long long value[10000];

void init(int n)
{
    for(int i=1;i<=n;i++)
    {
        parent[i]=i;
        rnk[i]=0;
        value[i]=1;
    }
}

int Find(int x)
{
    if(parent[x]==x)
        return x;

    parent[x]=Find(parent[x]);
    return parent[x];
}

bool Union(int x,int y,int bonus)
{
    int px=Find(x);
    int py=Find(y);

    if(px==py)
        return false;

    long long newValue=value[px]+value[py]+bonus;

    if(rnk[px]>rnk[py])
    {
        parent[py]=px;
        value[px]=newValue;
    }
    else if(rnk[py]>rnk[px])
    {
        parent[px]=py;
        value[py]=newValue;
    }
    else
    {
        parent[py]=px;
        rnk[px]++;
        value[px]=newValue;
    }

    return true;
}

int main()
{
    int N,M;
    cin>>N>>M;

    init(N);

    while(M--)
    {
        int a,b,v;
        cin>>a>>b>>v;

        int pa=Find(a);
        int pb=Find(b);

        if(pa==pb)
        {
            cout<<"ALREADY MERGED"<<endl;
        }
        else
        {
            Union(a,b,v);

            int root=Find(a);
            cout<<value[root]<<endl;
        }
    }
}
