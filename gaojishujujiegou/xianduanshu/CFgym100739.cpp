#include<iostream>
#include<cstdio>
using namespace std;
class node{
    public:
        int length;
        int ans;
        int le;
        int ri;
        int sum;
        node(int ,int ,int ,int ,int );
        node & operator=(node);
        node operator+(node );
};
node::node(int le1=0,int a1=0,int l1=0,int r1=0,int s1=0):length(le1),ans(a1),le(l1),ri(r1),sum(s1){}
node& node::operator=(node n1){
    length = n1.length;
    ans = n1.ans;
    le = n1.le;
    ri = n1.ri;
    sum = n1.sum;
    return *this;
}
node node::operator+(node n1){
    node u;
    u.ans = ans+n1.ans;
    u.sum = sum^n1.sum;
    u.le = sum?n1.length-n1.le:n1.le;
    u.le+= le;
    u.ri = n1.sum?length-ri:ri;
    u.ri+= n1.ri;
    u.ans+=ri*(n1.length-n1.le)+(length-ri)*n1.le;
    return u;
}
class SegmentTree{
    private:
        int n;
        node* t;
        inline int ls(int x){return x<<1;}
        inline int rs(int x){return x<<1|1;}
        void update_in(int ,int ,int ,int ,int);
        node query_in(int ,int ,int ,int ,int);
    public:        
        void update(int ,int );
        void build(int ,int ,int ,int *,int );
        node query(int ,int );
};
void SegmentTree::update_in(int p,int pl,int pr,int x,int d){
    if(pl==pr){
        t[p] = node(1,d,d,d,d);
        return ;
    }
    int mid = (pl+pr)>>1;
    if(x<=mid){update_in(ls(p),pl,mid,x,d);}
    else{update_in(rs(p),mid+1,pr,x,d);}
    t[p] = t[ls(p)]+t[rs(p)];
}
node SegmentTree::query_in(int p,int pl,int pr,int l,int r){
    if(l<=pl && r>=pr){return t[p];}
    node u;
    int mid = (pl+pr)>>1;
    if(l<=mid){u = query_in(ls(p),pl,mid,l,r);}
    if(r>mid){u = u+query_in(rs(p),mid+1,pr,l,r);}
    return u;
}
void SegmentTree::update(int x,int d){
    update_in(1,1,n,x,d);
}
node SegmentTree::query(int l,int r){
    return query_in(1,1,n,l,r);
}
int main(){
    node u;
    cout<<1;
    return 0;
}