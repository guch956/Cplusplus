#include<iostream>
#include<cstdio>
using namespace std;
class Lian{
    private:
        int max_n;
        int n;
        int* nex;
        int* to;
        int* head;
        int* update(int ,int *);
    public:
        Lian(int );
        void adde(int ,int );
        int gethead(int );
        int next(int );
        int getto(int );          
};
Lian::Lian(int m){
    n = 0;
    max_n = 1;
    nex = new int [2];
    to = new int [2];
    head = new int [m+1];
    for(int i=1;i<=m;i++){
        head[i] = 0;
    }
}
int* Lian::update(int m,int * p){
    int* q = new int [2*m+1];
    for(int i=1;i<=m;i++){
        q[i] = p[i];
    }
    delete [] p;
    return q;
}
void Lian::adde(int u,int v){
    n++;
    to[n] = v;
    nex[n] = head[u];
    head[u] = n;
    if(n==max_n){
        to = update(n,to);
        nex = update(n,nex);
        max_n = max_n<<1;
    }
}
int Lian::gethead(int x){return head[x];}
int Lian::getto(int x){return to[x];}
int Lian::next(int x){return nex[x];}
class Tree{
    protected:
        int n;
        int* fa;
        int* dfm;
        int dfn;
        int* siz;
        int* deep;
        int* son;
        int* top;
    private:
        Lian g;
    public:
        Tree(int );
        void adde(int ,int );
        void dfs1(int ,int );
        void dfs2(int ,int );
        int lca(int ,int );
};
Tree::Tree(int n0):g(n0){
    n = n0;
    fa = new int [n+1];
    dfm = new int [n+2];
    siz = new int [n+1];
    son = new int [n+1];
    top = new int [n+1];
    deep = new int [n+1];
    dfn = 0;
    siz[0] = 0;
    deep[0] = 0;
    dfm[n+1] = n+1;
}
void Tree::adde(int u,int v){
    g.adde(u,v);
    g.adde(v,u);
}
void Tree::dfs1(int s,int f){
    siz[s] = 1;
    son[s] = 0;
    fa[s] = f;
    deep[s] = deep[f]+1;
    int i;
    for(i = g.gethead(s);i;i = g.next(i)){
        if(g.getto(i)==f)continue;
        dfs1(g.getto(i),s);
        if(siz[g.getto(i)]>siz[son[s]]){
            son[s] = g.getto(i);
        }
        siz[s]+=siz[g.getto(i)];
    }
}
void Tree::dfs2(int s,int t){
    dfm[s] = ++dfn;
    top[s] = t;
    if(son[s]){dfs2(son[s],t);}
    int i;
    for(i=g.gethead(s);i;i=g.next(i)){
        if(g.getto(i)==fa[s] || g.getto(i)==son[s])continue;
        dfs2(g.getto(i),g.getto(i));
    }
}
int Tree::lca(int u,int v){
    while(top[u]!=top[v]){
        if(deep[top[u]]<deep[top[v]]){swap(u,v);}
        u = fa[top[u]];
    }
    if(deep[u]>deep[v]){swap(u,v);}
    return u;
}
class BIT{
    private:
        int n;
        int* tree;
        int lowbit(int x){return x&(-x);}
    public:
        BIT(int );
        void update(int x,int d);
        int chaxun(int x);
};
BIT::BIT(int n0){
    n = n0;
    tree = new int [n+1];
    for(int i=1;i<=n;i++){
        tree[i] = 0;
    }
}
void BIT::update(int x,int d){
    while(x<=n){
        tree[x] = tree[x]^d;
        x+=lowbit(x);
    }
}
int BIT::chaxun(int x){
    int ans = 0;
    while(x){
        ans = ans^tree[x];
        x -= lowbit(x);
    }
    return ans;
}
class Tree_xor:public Tree{
    private:
        int* value;
        BIT B;
    public:
        Tree_xor(int );
        int query(int ,int );
        void update(int ,int );
};
Tree_xor::Tree_xor(int n0):Tree(n0),B(n0){
    value = new int [n0+1];
    for(int i = 1;i<=n;i++){value[i] = 0;}
}
void Tree_xor::update(int x,int d){
    B.update(dfm[x],value[x]^d);
    B.update(dfm[x]+siz[x],value[x]^d);
    value[x] = d;
}
int Tree_xor::query(int u,int v){
    int l = lca(u,v);
    return B.chaxun(dfm[u])^B.chaxun(dfm[v])^value[l];
}
int main(){
    int n,i,a,b,q;
    int* p;
    scanf("%d %d",&n,&q);
    Tree_xor T(n);
    p = new int [n+1];
    for(i=1;i<=n;i++){
        scanf("%d",p+i);
    }
    for(i=1;i<n;i++){
        scanf("%d %d",&a,&b);
        T.adde(a,b);
    }
    T.dfs1(1,0);
    T.dfs2(1,1);
    for(i=1;i<=n;i++){
        T.update(i,p[i]);
    }
    while(q--){
        scanf("%d %d %d",&i,&a,&b);
        if(i==1){
            T.update(a,b);
        }
        else{
            printf("%d\n",T.query(a,b));
        }
    }
    return 0;
}