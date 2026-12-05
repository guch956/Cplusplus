#include<iostream>
#include<cstdio>
using namespace std;
class Tree{
    protected:
        int n;
        int* to;
        int* nex;
        int* head;
        int* val;
        int ent;
    public:
        Tree(int );
        void adde(int ,int ,int );
};
Tree::Tree(int n0){
    n = n0;
    ent = 0;
    to = new int[2*n];
    nex = new int[2*n];
    val = new int[2*n];
    head = new int[n+1];
    for(int i=0;i<=n;i++){head[i] = 0;}
}
void Tree::adde(int u,int v,int a){
    ent++;
    to[ent] = v;
    nex[ent] = head[u];
    val[ent] = a;
    head[u] = ent;
}
class Tree_:public Tree{
    private:
        int** dp; 
        int sum;
    public:
        Tree_(int );
        int gcd(int ,int );
        void dfs(int ,int );
        void print();

};
void Tree_::print(){
    int d=gcd(n*n,2*sum+n);
    std::cout<<(2*sum+n)/d<<'/'<<n*n/d<<endl;
}
Tree_::Tree_(int n0):Tree(n0){
    dp = new int*[n+1];
    sum = 0;
    for(int i=1;i<=n;i++){
        dp[i] = new int [3];
    }
}
void Tree_::dfs(int s,int f){
    int i,j;
    dp[s][0] = 1;
    dp[s][1] = dp[s][2] = 0;
    for(i=head[s];i;i=nex[i]){
        if(to[i]==f){continue;}
        dfs(to[i],s);
        for(j=0;j<3;j++){
            sum += dp[s][j]*dp[to[i]][2*(j+val[i])%3];
        }
        for(j=0;j<3;j++){
            dp[s][j] += dp[to[i]][(j+2*val[i])%3];
        }
    }
}
int Tree_::gcd(int x,int y){
    if(y==0){return x;}
    return gcd(y,x%y);
}
int main(){
    int n,i,a,b,c;
    scanf("%d",&n);
    Tree_ T(n);
    for(i=1;i<n;i++){
        scanf("%d %d %d",&a,&b,&c);
        T.adde(a,b,c);
        T.adde(b,a,c);
    }
    T.dfs(1,1);
    T.print();
    return 0;
}