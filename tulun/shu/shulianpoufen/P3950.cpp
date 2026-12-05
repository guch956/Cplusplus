#include<iostream>
#include<cstdio>
#include<cstring>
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
class SegmentTree{
    private:
        int n;
        int *tree;
        int *tag;
        void push_up(int );
        int query_in(int ,int ,int ,int ,int );
        void update_in(int ,int ,int ,int ,int ,int );
        void push_down(int ,int );
        inline void addtag(int p,int d,int l){
            tag[p]+=d;
            tree[p]+=d*l;
        };
        inline int ls(int x){return x<<1;}
        inline int rs(int x){return x<<1|1;}
    public:
        SegmentTree(int );
        void update(int ,int ,int );
        int query(int ,int );
};
SegmentTree::SegmentTree(int n0){
    n = n0;
    tree = new int [(n<<2)+1];
    tag = new int [(n<<2)+1];
    memset(tree,0,4*(n<<2)+4);
    memset(tag,0,4*(n<<2)+4);
}
void SegmentTree::push_down(int p,int l){
    addtag(ls(p),tag[p],(l+1)>>1);
    addtag(rs(p),tag[p],l>>1);
    tag[p] = 0;
}
void SegmentTree::push_up(int p){
    tree[p] = tree[ls(p)]+tree[rs(p)];
}
void SegmentTree::update_in(int p,int pl,int pr,int l,int r,int d){
    if(l<=pl && r>=pr){addtag(p,d,pr-pl+1);return ;}
    int mid = (pl+pr)>>1;
    push_down(p,pr-pl+1);
    if(l<=mid){update_in(ls(p),pl,mid,l,r,d);}
    if(r>mid){update_in(rs(p),mid+1,pr,l,r,d);}
    push_up(p);
}
void SegmentTree::update(int l,int r,int d){
    update_in(1,1,n,l,r,d);
}
int SegmentTree::query_in(int p,int pl,int pr,int l,int r){
    if(l<=pl && r>=pr){return tree[p];}
    int mid = (pl+pr)>>1,ans = 0;
    push_down(p,pr-pl+1);
    if(l<=mid){ans+=query_in(ls(p),pl,mid,l,r);}
    if(r>mid){ans+=query_in(rs(p),mid+1,pr,l,r);}
    return ans;
}
int SegmentTree::query(int l,int r){
    return query_in(1,1,n,l,r);
}
class Tree_P3950:public Tree{
    private:
        SegmentTree T;
    public:
        Tree_P3950(int );
        void update(int ,int );
        bool query(int ,int );
};
Tree_P3950::Tree_P3950(int n0):Tree(n0),T(n0){}
void Tree_P3950::update(int p,int d){
    T.update(dfm[p],dfm[p]+siz[p]-1,d);
}
bool Tree_P3950::query(int p,int q){
    int l = lca(p,q);
    int a = T.query(dfm[p],dfm[p]),b = T.query(dfm[q],dfm[q]),c = T.query(dfm[l],dfm[l]);
    return a+b==2*c;
}
class Main:public Tree_P3950{
    private:
        int *A;
    public:
        Main(int ,int );
};
Main::Main(int n0,int q):Tree_P3950(n0){
    int i,a,b,j=0;
    char c;
    A = new int [q+1];
    for(i=1;i<n;i++){
        scanf("%d %d",&a,&b);
        adde(a,b);
    }
    dfs1(1,0);
    dfs2(1,1);
    while(q--){
        cin>>c;
        if(c=='U'){
            scanf("%d",&i);
            update(A[i],-1);
        }
        else{
            scanf("%d %d",&a,&b);
            if(c=='Q'){
                if(query(a,b)){printf("Yes\n");}
                else{printf("No\n");}
            }
            else{
                if(fa[b]==a){swap(a,b);}
                update(a,1);
                A[++j] = a;
            }
        }
    }
}
int main(){
    int n,q;
    scanf("%d %d",&n,&q);
    Main m(n,q);
    return 0;
}