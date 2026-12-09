#include<iostream>
#include<cstdio>
using namespace std;
typedef long long ll;
class Tree{
    private:
    static const int N=67;
    ll F[N];
    int erfen(ll);
    int get(ll,ll *);
    public:
    Tree();
    ll lca(ll ,ll);

};
Tree::Tree(){
    int i;
    F[0] = 0;
    F[1] = 1;
    for(i=2;i<N;i++){
        F[i] = F[i-1]+F[i-2];
    }
}
int Tree::erfen(ll a){
    int l = 2,r = N-1,mid;
    while(l<r){
        mid = (l+r+1)>>1;
        if(F[mid]<a){l = mid;}
        else{r = mid-1;}
    }
    return l;
}
ll Tree::lca(ll a,ll b){
    ll fa_a[N],fa_b[N];
    int d_a,d_b,i;
    if(a==b){return a;}
    d_a = get(a,fa_a);
    d_b = get(b,fa_b);
    for(i=0;;i++){
        if(fa_a[d_a-i]!=fa_b[d_b-i]){
            i--;break;
        }
    }
    return fa_a[d_a-i];
}
int Tree::get(ll a,ll f[]){
    int d=0,k;
    while(a>1){
        f[++d] = a;
        k = erfen(a);
        a = a-F[k];
    }
    f[++d] = 1;
    return d;
}
int main(){
    int q;
    ll a,b;
    Tree T;
    scanf("%d",&q);
    while(q--){
        scanf("%lld %lld",&a,&b);
        printf("%lld\n",T.lca(a,b));
    }
    return 0;
}