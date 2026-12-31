// Rookie Season, episode 8: the fast program that made the film's games. One file, no libraries.
//   gcc -O3 -march=native -ffast-math -w -o self_play self_play.c -lm
//   ./self_play zero r0.net r0.pol                                              random numbers, no teacher
//   NOISE=0.25 SEED=1 ./self_play gen8 a200:r0.net:r0.pol 2400 9999 d1.bin       it plays itself, 200 looks a move, with random turns
//   LR=.0015 MODE8=share INIT=r0.pol ./self_play pol8 d1.bin 4 r1.pol            the pointer learns from the shares of the looks
//   LR=.0015 INIT=r0.net ./self_play val8 d1.bin 8 r1.net                        the judge learns from who won
//   OPEN=8 ./self_play match a200:r1.net:r1.pol a200:r0.net:r0.pol 100 9999      new against old
// It grew out of the test programs of earlier episodes, so there are more commands inside than the ones above.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef struct{int8_t b[128];int8_t side,cr,ep;int16_t half;uint8_t k[2];}B; // white>0; P1 N2 B3 R4 Q5 K6
typedef struct{uint8_t f,t,p,x;}M;
static uint64_t S=88172645463325252ULL;static inline uint32_t rnd(){S^=S<<13;S^=S>>7;S^=S<<17;return S>>32;}
static const int ND[8]={31,33,14,18,-31,-33,-14,-18},KD[8]={1,-1,16,-16,15,17,-15,-17};
static void init(B*q){memset(q,0,sizeof*q);int r[8]={4,2,3,5,6,3,2,4};for(int i=0;i<8;i++){q->b[i]=r[i];q->b[16+i]=1;q->b[96+i]=-1;q->b[112+i]=-r[i];}q->side=1;q->cr=15;q->ep=-1;q->k[0]=4;q->k[1]=116;}
static int att(const B*q,int s,int by){for(int i=0;i<8;i++){int t=s+ND[i];if(!(t&0x88)&&q->b[t]==2*by)return 1;}
 for(int i=0;i<8;i++){int t=s,n=0;for(;;){t+=KD[i];if(t&0x88)break;n++;int p=q->b[t];if(!p)continue;p*=by;if(p>0){if(n==1&&p==6)return 1;if(p==5)return 1;if(i<4&&p==4)return 1;if(i>=4&&p==3)return 1;}break;}}
 int a=s-16*by-1,c=s-16*by+1;if(!(a&0x88)&&q->b[a]==by)return 1;if(!(c&0x88)&&q->b[c]==by)return 1;return 0;}
static inline int chk(const B*q){return att(q,q->k[q->side<0],-q->side);}
static void mk(B*q,M m){int s=q->side,p=q->b[m.f]*s;q->half++;if(q->b[m.t]||p==1)q->half=0;
 if(p==1&&m.t==q->ep)q->b[m.t-16*s]=0;q->b[m.t]=m.p?m.p*s:q->b[m.f];q->b[m.f]=0;q->ep=-1;
 if(p==1&&abs(m.t-m.f)==32)q->ep=(m.f+m.t)/2;
 if(p==6){q->k[s<0]=m.t;q->cr&=s>0?12:3;if(m.t-m.f==2){q->b[m.f+1]=q->b[m.f+3];q->b[m.f+3]=0;}if(m.f-m.t==2){q->b[m.f-1]=q->b[m.f-4];q->b[m.f-4]=0;}}
 #define C(x,v) if(m.f==x||m.t==x)q->cr&=~v;
 C(7,1)C(0,2)C(119,4)C(112,8) q->side=-s;}
static int gen(const B*q,M*o){int n=0,s=q->side;
 #define A(F,T,P) o[n++]=(M){F,T,P,0}
 for(int f=0;f<128;f++){if(f&8){f+=7;continue;}int p=q->b[f]*s;if(p<=0)continue;
 if(p==1){int t=f+16*s,last=(t>>4)==(s>0?7:0);if(!q->b[t]){if(last)for(int k=5;k>=2;k--)A(f,t,k);else{A(f,t,0);if((f>>4)==(s>0?1:6)&&!q->b[t+16*s])A(f,t+16*s,0);}}
  for(int d=-1;d<=1;d+=2){int u=t+d;if(u&0x88)continue;if(q->b[u]*s<0||u==q->ep){if(last)for(int k=5;k>=2;k--)A(f,u,k);else A(f,u,0);}}}
 else if(p==2||p==6){const int*D=p==2?ND:KD;for(int i=0;i<8;i++){int t=f+D[i];if(!(t&0x88)&&q->b[t]*s<=0)A(f,t,0);}
  if(p==6){int c=s>0?q->cr:q->cr>>2;if(c&&!att(q,f,-s)){if((c&1)&&!q->b[f+1]&&!q->b[f+2]&&!att(q,f+1,-s))A(f,f+2,0);if((c&2)&&!q->b[f-1]&&!q->b[f-2]&&!q->b[f-3]&&!att(q,f-1,-s))A(f,f-2,0);}}}
 else for(int i=(p==3?4:0);i<(p==4?4:8);i++)for(int t=f+KD[i];!(t&0x88);t+=KD[i]){if(q->b[t]*s>0)break;A(f,t,0);if(q->b[t])break;}}
 return n;}
static inline int ok(const B*q,M m,B*r){*r=*q;mk(r,m);return !att(r,r->k[q->side<0],-q->side);}
static int legal(const B*q,M*o){M t[256];int n=gen(q,t),k=0;B r;for(int i=0;i<n;i++)if(ok(q,t[i],&r))o[k++]=t[i];return k;}
static int insuf(const B*q){int c=0;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}int p=abs(q->b[i]);if(p==1||p>=4&&p!=6)return 0;if(p==2||p==3)c++;}return c<=1;}
static uint64_t hsh(const B*q){uint64_t h=1469598103934665603ULL;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}h=(h^(uint8_t)(q->b[i]+7))*1099511628211ULL;}h=(h^(q->side+2+q->cr*8+(q->ep+1)*256))*1099511628211ULL;return h;}
static const int V[7]={0,1,3,3,5,9,0};
static int mat(const B*q){int v=0;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}int p=q->b[i];v+=p>0?V[p]:-V[-p];}return v*q->side;}
// random playout: result for white 1/0/-1
static long PL=0;
static int playout(B q,int cap){M o[256];B r;for(int d=0;d<cap;d++){int n=gen(&q,o);int found=0;while(n){int i=rnd()%n;if(ok(&q,o[i],&r)){found=1;break;}o[i]=o[--n];}PL++;
 if(!found)return chk(&q)?-q.side:0;q=r;if(q.half>=100||(q.half==0&&insuf(&q)))return 0;}return 0;}
static M mc(const B*q,int N,double*out){M o[256];int n=legal(q,o),bi=0;double bs=-9;for(int i=0;i<n;i++){B r=*q;mk(&r,o[i]);int s=0;for(int g=0;g<N;g++)s+=playout(r,600)*q->side;double v=(double)s/N+1e-7*(rnd()%100);if(v>bs){bs=v;bi=i;}}if(out)*out=bs;return o[bi];}
// negamax material; opp=1 suspicious
static long NN=0;
static int ab(const B*q,int d,int a,int b){NN++;M o[256];int n=gen(q,o),any=0;if(d==0){B r;for(int i=0;i<n&&!any;i++)any=ok(q,o[i],&r);if(!any)return chk(q)?-1000:0;return mat(q);}
 B r;for(int pass=0;pass<2;pass++)for(int i=0;i<n;i++){int c=q->b[o[i].t]!=0;if(c==pass)continue;if(!ok(q,o[i],&r))continue;any=1;int v=-ab(&r,d-1,-b,-a);if(v>a)a=v;if(a>=b)return a;}
 if(!any)return chk(q)?-1000-d:0;return a;}
static M srch(const B*q,int d){M o[256],best[256];int n=legal(q,o),k=0,bs=-9999;for(int i=0;i<n;i++){B r=*q;mk(&r,o[i]);int v=-ab(&r,d-1,-9999,-(bs-1));if(v>bs){bs=v;k=0;}if(v==bs)best[k++]=o[i];}return best[rnd()%k];}
void fen(B*q,const char*f){memset(q,0,sizeof*q);int r=7,c=0;const char*P=" PNBRQK";for(;*f!=' ';f++){if(*f=='/'){r--;c=0;}else if(*f<'9')c+=*f-'0';else{int s=*f>='a'?-1:1;int p=strchr(P,s<0?*f-32:*f)-P;q->b[r*16+c]=p*s;if(p==6)q->k[s<0]=r*16+c;c++;}}f++;q->side=*f=='w'?1:-1;f+=2;for(;*f&&*f!=' ';f++){if(*f=='K')q->cr|=1;if(*f=='Q')q->cr|=2;if(*f=='k')q->cr|=4;if(*f=='q')q->cr|=8;}q->ep=-1;}
#include <time.h>
static const int PV[7]={0,100,161,289,485,1230,0};
#define MATE 100000
static long LK=0;static int CUT=1;
static int cntp(const B*q){int v=0;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}int p=q->b[i];v+=p>0?PV[p]:-PV[-p];}return v*q->side;}
static int NET=0;static int netv(const B*q);static inline int cnt(const B*q){return NET?netv(q):cntp(q);}
static int anyl(const B*q){M o[256];B r;int n=gen(q,o);for(int i=0;i<n;i++)if(ok(q,o[i],&r))return 1;return 0;}
static void sortm(const B*q,M*o,int n){int k[256];for(int i=0;i<n;i++){int x=abs(q->b[o[i].t]);k[i]=(x?PV[x]*10-PV[abs(q->b[o[i].f])]+20000:0)+(o[i].p?PV[o[i].p]*10:0);}for(int i=1;i<n;i++){M m=o[i];int a=k[i],j=i;while(j&&k[j-1]<a){o[j]=o[j-1];k[j]=k[j-1];j--;}o[j]=m;k[j]=a;}}
static int quiet(const B*q,int a,int b,int h){LK++;if(!anyl(q))return chk(q)?-MATE:0;int in=chk(q);if(!in||h>8){int v=cnt(q);if(v>=b||h>8)return v;if(v>a)a=v;}
 M o[256];B r;int n=gen(q,o);sortm(q,o,n);for(int i=0;i<n;i++){if(!in&&!q->b[o[i].t]&&!o[i].p)continue;if(!ok(q,o[i],&r))continue;int v=-quiet(&r,-b,-a,h+1);if(v>a)a=v;if(a>=b)return a;}return a;}
static int ask(const B*q,int d,int a,int b,int Q){if(!d){if(Q)return quiet(q,a,b,0);LK++;return anyl(q)?cnt(q):chk(q)?-MATE:0;}
 LK++;M o[256];B r;int n=gen(q,o),any=0;if(CUT)sortm(q,o,n);int bs=-1000000;for(int i=0;i<n;i++){if(!ok(q,o[i],&r))continue;any=1;int v=CUT?-ask(&r,d-1,-b,-(a>bs?a:bs),Q):-ask(&r,d-1,-1000000,1000000,Q);if(v>bs)bs=v;if(CUT&&bs>=b)return bs;}
 return any?bs:chk(q)?-MATE-d:0;}
static int root(const B*q,int d,int Q,M*best,int*sc){M o[256];int n=legal(q,o),k=0,bs=-1000000;for(int i=n-1;i>0;i--){int j=rnd()%(i+1);M t=o[i];o[i]=o[j];o[j]=t;}if(CUT)sortm(q,o,n);for(int i=0;i<n;i++){B r=*q;mk(&r,o[i]);int v=CUT?-ask(&r,d-1,-1000000,-(bs-1),Q):-ask(&r,d-1,-1000000,1000000,Q);if(v>bs){bs=v;k=0;}if(v==bs)best[k++]=o[i];}*sc=bs;return k;}
static int m1(const B*q){M o[256];B r;int n=gen(q,o);for(int i=0;i<n;i++)if(ok(q,o[i],&r)&&chk(&r)&&!anyl(&r))return 1;return 0;}
static M play(const char*p,const B*q){M b[256];int s,k;if(*p=='c'){k=root(q,2,0,b,&s);if(s>=MATE)return b[rnd()%k];for(int i=k-1;i>0;i--){int j=rnd()%(i+1);M t=b[i];b[i]=b[j];b[j]=t;}for(int i=0;i<k;i++){B a=*q;mk(&a,b[i]);M z[256];int n=legal(&a,z);for(int j=0;j<n;j++){B r=a;mk(&r,z[j]);if(m1(&r))return b[i];}}return b[0];}
 k=root(q,atoi(p+1),*p=='q',b,&s);return b[rnd()%k];}
#include <time.h>
typedef struct{uint8_t n;int8_t r;uint16_t x[32];uint32_t g;}P;
typedef struct{int H;float w[768][128],b[128],v[128],c;}Net;
static Net*CURN;static int LIN=0;
static int feat(const B*q,uint16_t*x){int n=0,s=q->side;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}int p=q->b[i]*s;if(!p)continue;int sq=(i>>4)*8+(i&7);if(s<0)sq^=56;x[n++]=(p>0?p-1:5-p)*64+sq;}return n;}
static float fwd(const Net*N,const uint16_t*x,int n,float*h){int H=N->H;memcpy(h,N->b,H*4);for(int i=0;i<n;i++){const float*w=N->w[x[i]];for(int j=0;j<H;j++)h[j]+=w[j];}float o=N->c;for(int j=0;j<H;j++)o+=((LIN||h[j]>0)?h[j]:0)*N->v[j];return o;}
static int netv(const B*q){uint16_t x[32];float h[128];int n=feat(q,x);float o=fwd(CURN,x,n,h)*400;return o>20000?20000:o<-20000?-20000:(int)o;}
static Net*loadn(const char*f){Net*N=calloc(1,sizeof*N);FILE*F=fopen(f,"rb");if(!F){puts("no net");exit(1);}fread(N,sizeof*N,1,F);fclose(F);return N;}

typedef struct{uint8_t n,m,y;uint32_t g;uint16_t x[32],l[80];}R6;
typedef struct{uint8_t n,m,y,hot;int8_t r;uint32_t g;uint16_t x[32],l[80],s[80];}R8;
typedef struct{int H;float w[768][128],b[128],u[4096][128],c[4096];}Pol;
static int code(const B*q,M m){int f=(m.f>>4)*8+(m.f&7),t=(m.t>>4)*8+(m.t&7);if(q->side<0){f^=56;t^=56;}return f*64+t;}
static void hid(const Pol*N,const uint16_t*x,int n,float*h){int H=N->H;memcpy(h,N->b,H*4);for(int i=0;i<n;i++){const float*w=N->w[x[i]];for(int j=0;j<H;j++)h[j]+=w[j];}for(int j=0;j<H;j++)if(h[j]<0)h[j]=0;}
static float scr(const Pol*N,const float*h,int k){float o=N->c[k];const float*u=N->u[k];int H=N->H;for(int j=0;j<H;j++)o+=h[j]*u[j];return o;}
static Pol*CURP;static int KW=0,MODE=0,ROOTS=1; // MODE 0: K moves for both sides, 1: K for me and ALL of yours, 2: ALL of mine and K of yours, 3: never skip, only look at the favourites first
static long PK=0;
static void rankm(const B*q,M*o,float*s,int n){uint16_t x[32];float h[128];int f=feat(q,x);PK++;hid(CURP,x,f,h);for(int i=0;i<n;i++)s[i]=scr(CURP,h,code(q,o[i]))+(o[i].p&&o[i].p!=5?-9:0);for(int i=1;i<n;i++){M m=o[i];float a=s[i];int j=i;while(j&&s[j-1]<a){o[j]=o[j-1];s[j]=s[j-1];j--;}o[j]=m;s[j]=a;}}
// ask, but only the KW moves it points at (all of them when in check)
static int askk(const B*q,int d,int a,int b){if(!d)return quiet(q,a,b,0);LK++;M o[256];float s[256];int n=legal(q,o);if(!n)return chk(q)?-MATE-d:0;rankm(q,o,s,n);int mine=q->side==ROOTS;if(n>KW&&!chk(q)&&(MODE==0||(MODE==1&&mine)||(MODE==2&&!mine)))n=KW;int bs=-1000000;for(int i=0;i<n;i++){B r=*q;mk(&r,o[i]);int v=-askk(&r,d-1,-b,-(a>bs?a:bs));if(v>bs)bs=v;if(bs>=b)return bs;}return bs;}
static int rootk(const B*q,int d,M*best,int*sc){M o[256];float s[256];int n=legal(q,o),k=0,bs=-1000000;rankm(q,o,s,n);ROOTS=q->side;if(n>KW&&!chk(q)&&MODE<2)n=KW;for(int i=0;i<n;i++){B r=*q;mk(&r,o[i]);int v=-askk(&r,d-1,-1000000,-(bs-1));if(v>bs){bs=v;k=0;}if(v==bs)best[k++]=o[i];}*sc=bs;return k;}
typedef struct{char p[8];Net*n;Pol*o;}Pl;
static Pol*loadp(const char*f){Pol*N=calloc(1,sizeof*N);FILE*F=fopen(f,"rb");if(!F){puts("no pol");exit(1);}fread(N,sizeof*N,1,F);fclose(F);return N;}
static Pl pl(const char*s){Pl r={0};char z[300];strcpy(z,s);char*c=strchr(z,':');if(c)*c++=0;strcpy(r.p,z);if(*z=='i'){r.o=loadp(c);return r;}if(strchr("tmyfau",*z)){char*d=strchr(c,':');*d++=0;r.o=loadp(d);}if(c)r.n=loadn(c);return r;}
// aN: AlphaZero's way. N looks, one at a time. Each goes where (how good it has looked so far + how much the pointer likes it / how often it's been tried) is biggest. Nothing is banned.
// uN: the same, but the pointer has no opinion (every move liked equally). QL=1: at the end of a line it finishes the fight before judging, like q does
typedef struct{int kid,nk;M m;float p;int n;float w;}Nd;static Nd*T6=0;static int nT=0;static float CP=1.5;static int FLAT=0;
static double expand(int v,const B*q){M o[256];float s[256];int n=legal(q,o);if(!n){T6[v].nk=-1;return chk(q)?-1:0;}rankm(q,o,s,n);double Z=0,mx=s[0];for(int i=0;i<n;i++)Z+=exp(s[i]-mx);T6[v].kid=nT;T6[v].nk=n;for(int i=0;i<n;i++)T6[nT++]=(Nd){0,0,o[i],FLAT?1.f/n:(float)(exp(s[i]-mx)/Z),0,0};int c=getenv("QL")?quiet(q,-1000000,1000000,0):(LK++,cnt(q));return 2/(1+exp(-c/400.))-1;}
static double sim(int v,B*q,int dep){Nd*N=T6+v;if(N->nk<0)return chk(q)?-1:0;if(q->half>=100||dep>60)return 0;if(!N->nk)return expand(v,q);int b=-1;double bs=-1e9,sq=sqrt(N->n+1.);double fpu=N->n?0:0;for(int i=N->kid;i<N->kid+N->nk;i++){Nd*k=T6+i;double u=(k->n?-k->w/k->n:(N->n?N->w/N->n-.2:0))+CP*k->p*sq/(1+k->n);if(u>bs){bs=u;b=i;}}mk(q,T6[b].m);double r=sim(b,q,dep+1);T6[b].n++;T6[b].w+=r;return -r;}
// AlphaZero's shake: at the first move only, mix the pointer's percentages with random ones (Dirichlet). NOISE=0.25 ALPHA=0.3 are the paper's numbers for chess. Only gen8 turns it on.
static double EPS=0,ALPHA=.3;static uint64_t NS=88172645463325252ULL;static double un(){NS^=NS<<13;NS^=NS>>7;NS^=NS<<17;return((NS>>11)+.5)/9007199254740992.;}
static double gam(double k){double b=1;if(k<1){b=pow(un(),1/k);k+=1;}double d=k-1/3.,c=1/sqrt(9*d);for(;;){double x=sqrt(-2*log(un()))*cos(6.283185307179586*un()),v=1+c*x;if(v<=0)continue;v=v*v*v;if(log(un())<.5*x*x+d-d*v+d*log(v))return b*d*v;}}
static void noise(){int k=T6[0].kid,n=T6[0].nk;double z[256],t=1e-300;for(int i=0;i<n;i++)t+=z[i]=gam(ALPHA);for(int i=0;i<n;i++)T6[k+i].p=(1-EPS)*T6[k+i].p+EPS*z[i]/t;}
static int az(const B*q,int N,M*best,int*sc,int show){if(!T6)T6=malloc(sizeof(Nd)*12000000);if(getenv("CP"))CP=atof(getenv("CP"));nT=1;T6[0]=(Nd){0};B r=*q;expand(0,&r);if(EPS>0)noise();for(int i=0;i<N;i++){r=*q;double v=sim(0,&r,0);T6[0].n++;T6[0].w+=v;}int b=T6[0].kid;for(int i=T6[0].kid;i<T6[0].kid+T6[0].nk;i++)if(T6[i].n>T6[b].n)b=i;best[0]=T6[b].m;*sc=T6[b].n?1000*(1-T6[b].w/T6[b].n)/2:0;
 if(show)for(int i=T6[0].kid;i<T6[0].kid+T6[0].nk;i++)printf("   %c%c%c%c liked %.1f%%, looked at %d times, looks worth %.0f\n",'a'+(T6[i].m.f&7),'1'+(T6[i].m.f>>4),'a'+(T6[i].m.t&7),'1'+(T6[i].m.t>>4),100*T6[i].p,T6[i].n,T6[i].n?50*(1-T6[i].w/T6[i].n):0);return 1;}
static int rt(Pl*p,const B*q,M*b,int*s){NET=!!p->n;CURN=p->n;CURP=p->o;int k;if(p->p[0]=='i'){float f[256];int n=legal(q,b);rankm(q,b,f,n);LK++;*s=0;k=1;}else if(strchr("au",p->p[0])){FLAT=p->p[0]=='u';k=az(q,atoi(p->p+1),b,s,getenv("SHOW")!=0);}else if(strchr("tmyf",p->p[0])){MODE=(int)(strchr("tmyf",p->p[0])[0]=='t'?0:p->p[0]=='m'?1:p->p[0]=='y'?2:3);KW=atoi(strchr(p->p,'k')+1);k=rootk(q,atoi(p->p+1),b,s);}else k=root(q,atoi(p->p+1),p->p[0]=='q',b,s);NET=0;return k;}
static M mv(Pl*p,const B*q){M b[256];int s,k=rt(p,q,b,&s);return b[rnd()%k];}
#define SEC ((double)(clock()-t0)/CLOCKS_PER_SEC)
static clock_t t0;
static int bk(const B*q,int s){static const int V[7]={0,2,6,6,10,18,0};int v=0;for(int i=0;i<128;i++){if(i&8){i+=7;continue;}int p=q->b[i];v+=p>0?V[p]:-V[-p];}return v*s;}
static int cmpi(const void*a,const void*b){return*(int*)a-*(int*)b;}
static int rep(uint64_t*H,int p){int k=0;for(int i=p;i>=0;i-=2)k+=H[i]==H[p];return k;}
int main(int c,char**a){S^=(uint64_t)(getenv("SEED")?atoi(getenv("SEED")):1)*0x9E3779B97F4A7C15ULL;for(int i=0;i<20;i++)rnd();t0=clock();B q;uint64_t H[500];

 if(!strcmp(a[1],"gen")){Pl A=pl(a[2]);FILE*F=fopen(a[5],"wb");int G=atoi(a[3]),g=0;long tot=0;static R6 b[500];for(;g<G&&SEC<atof(a[4]);g++){init(&q);int o=2+rnd()%9,n=0;for(int p=0;p<300;p++){M z[256];int k=legal(&q,z);if(!k||q.half>=100||insuf(&q))break;H[p]=hsh(&q);if(rep(H,p)>2)break;if(p<o){mk(&q,z[rnd()%k]);continue;}M m=mv(&A,&q);if(k>1){R6*r=b+n;memset(r,0,sizeof*r);r->n=feat(&q,r->x);r->g=g;int y=code(&q,m),c=0,at=-1;for(int i=0;i<k&&c<80;i++){int e=code(&q,z[i]),dup=0;for(int j=0;j<c;j++)dup|=r->l[j]==e;if(dup)continue;if(e==y)at=c;r->l[c++]=e;}r->m=c;if(at>=0){r->y=at;n++;}}if(rnd()%8==0)m=z[rnd()%k];mk(&q,m);}fwrite(b,sizeof(R6),n,F);tot+=n;}fclose(F);printf("%s: %d games, %ld boards, %.0fs\n",a[2],g,tot,SEC);return 0;}
 // gen8 PLAYER(aN) games secs out.bin : self-play that saves the SHARES of the looks and who won. First moves random, then 20 half-moves drawn by lot from the shares, then the most-looked-at move
 if(!strcmp(a[1],"gen8")){if(getenv("NOISE"))EPS=atof(getenv("NOISE"));if(getenv("ALPHA"))ALPHA=atof(getenv("ALPHA"));NS^=(uint64_t)(getenv("SEED")?atoi(getenv("SEED")):1)*0xD1B54A32D192ED03ULL;for(int i=0;i<20;i++)un();Pl A=pl(a[2]);FILE*F=fopen(a[5],"wb");int G=atoi(a[3]),g=0;long tot=0;int R[3]={0};static R8 b[500];static int sd[500];int TP=getenv("TP")?atoi(getenv("TP")):20;for(;g<G&&SEC<atof(a[4]);g++){init(&q);int o=2+rnd()%9,n=0,res=0,p;for(p=0;p<300;p++){M z[256];int k=legal(&q,z);if(!k){res=chk(&q)?-q.side:0;break;}if(q.half>=100||insuf(&q))break;H[p]=hsh(&q);if(rep(H,p)>2)break;if(p<o){mk(&q,z[rnd()%k]);continue;}M m=mv(&A,&q);Nd*N=T6;int tn=0;for(int i=N->kid;i<N->kid+N->nk;i++)tn+=T6[i].n;
   if(k>1){R8*r=b+n;memset(r,0,sizeof*r);r->n=feat(&q,r->x);r->g=g;r->hot=chk(&q);int y=code(&q,m),c=0;for(int i=N->kid;i<N->kid+N->nk&&c<80;i++){int e=code(&q,T6[i].m),j=0;while(j<c&&r->l[j]!=e)j++;if(j==c)r->l[c++]=e;r->s[j]+=T6[i].n;if(e==y)r->y=j;}r->m=c;sd[n]=q.side;n++;}
   if(p<o+TP){int t=rnd()%tn;for(int i=N->kid;i<N->kid+N->nk;i++){t-=T6[i].n;if(t<0){m=T6[i].m;break;}}}mk(&q,m);}for(int i=0;i<n;i++)b[i].r=res*sd[i];fwrite(b,sizeof(R8),n,F);tot+=n;R[res+1]++;}fclose(F);printf("%s: %d games, %ld boards, white/draw/black %d/%d/%d, %.0fs\n",a[2],g,tot,R[2],R[1],R[0],SEC);return 0;}

 // zero SEED-made random networks: ./self_play zero out.net out.pol
 if(!strcmp(a[1],"zero")){Net*N=calloc(1,sizeof*N);N->H=8;for(int i=0;i<768;i++)for(int j=0;j<8;j++)N->w[i][j]=((rnd()%2001)/1000.-1)*.08;for(int j=0;j<8;j++){N->b[j]=.1;N->v[j]=((rnd()%2001)/1000.-1)*.15;}FILE*F=fopen(a[2],"wb");fwrite(N,sizeof*N,1,F);fclose(F);
  Pol*P=calloc(1,sizeof*P);P->H=128;for(int i=0;i<768;i++)for(int j=0;j<128;j++)P->w[i][j]=((rnd()%2001)/1000.-1)*.1;for(int j=0;j<128;j++)P->b[j]=.1;for(int i=0;i<4096;i++)for(int j=0;j<128;j++)P->u[i][j]=((rnd()%2001)/1000.-1)*.05;F=fopen(a[3],"wb");fwrite(P,sizeof*P,1,F);fclose(F);return 0;}
 // pol8 in.bin,.. rounds out.pol : INIT=start. MODE8=share|pick. LR=
 if(!strcmp(a[1],"pol8")){long n=0;R8*D=0;char*f=strtok(a[2],",");for(;f;f=strtok(0,",")){FILE*F=fopen(f,"rb");fseek(F,0,2);long k=ftell(F)/sizeof(R8);rewind(F);D=realloc(D,(n+k)*sizeof(R8));fread(D+n,sizeof(R8),k,F);fclose(F);n+=k;}int PICK=getenv("MODE8")&&!strcmp(getenv("MODE8"),"pick");float LR=getenv("LR")?atof(getenv("LR")):.0005;
  long tr=0,te=0;R8*T=malloc((n/10+1000)*sizeof(R8));for(long i=0;i<n;i++)if(D[i].g%20==7&&te<n/10)T[te++]=D[i];else D[tr++]=D[i];for(long i=tr-1;i>0;i--){long j=(((uint64_t)rnd()<<16)^rnd())%(i+1);R8 t=D[i];D[i]=D[j];D[j]=t;}
  Pol*N=calloc(1,sizeof*N),*m=calloc(1,sizeof*N),*u=calloc(1,sizeof*N),*gr=calloc(1,sizeof*N);*N=*loadp(getenv("INIT"));int Hn=N->H,E=atoi(a[3]);long st=0;const int BS=512;
  for(int e=-1;e<E;e++){double L=0;float lr=LR*(e>=E*2/3?.1:e>=E/3?.4:1);if(e>=0)for(long s=0;s+BS<=tr;s+=BS){memset(gr,0,sizeof*gr);for(int z=0;z<BS;z++){R8*p=D+s+z;float h[128],sc[80],mx=-1e9,tn=0;hid(N,p->x,p->n,h);for(int k=0;k<p->m;k++){sc[k]=scr(N,h,p->l[k]);tn+=p->s[k];if(sc[k]>mx)mx=sc[k];}float Z=0;for(int k=0;k<p->m;k++)Z+=sc[k]=expf(sc[k]-mx);float t[128]={0};for(int k=0;k<p->m;k++){float y=PICK?k==p->y:p->s[k]/tn,d=sc[k]/Z-y;float*U=N->u[p->l[k]],*G=gr->u[p->l[k]];gr->c[p->l[k]]+=d;for(int j=0;j<Hn;j++){G[j]+=d*h[j];t[j]+=d*U[j];}}for(int j=0;j<Hn;j++)if(h[j]<=0)t[j]=0;for(int j=0;j<Hn;j++)gr->b[j]+=t[j];for(int i=0;i<p->n;i++){float*w=gr->w[p->x[i]];for(int j=0;j<Hn;j++)w[j]+=t[j];}}
    st++;float c1=1-powf(.9,st),c2=1-powf(.999,st),k=lr*sqrtf(c2)/c1;
    #define UP(X,K) {float*x=X(N),*q1=X(m),*q2=X(u),*g=X(gr);for(int i=0;i<K;i++){float G=g[i]/BS;q1[i]=.9f*q1[i]+.1f*G;q2[i]=.999f*q2[i]+.001f*G*G;x[i]-=k*q1[i]/(sqrtf(q2[i])+1e-8f);}}
    #define XW(o) (o->w[ii])
    #define XU(o) (o->u[ii])
    #define XB(o) (o->b)
    #define XC(o) (o->c)
    for(int ii=0;ii<768;ii++)UP(XW,Hn) for(int ii=0;ii<4096;ii++)UP(XU,Hn) UP(XB,Hn) UP(XC,4096)}
   double Ls=0;long t1=0,t5=0;for(long i=0;i<te;i++){R8*p=T+i;float h[128],s[80],mx=-1e9,tn=0;hid(N,p->x,p->n,h);for(int k=0;k<p->m;k++){s[k]=scr(N,h,p->l[k]);tn+=p->s[k];if(s[k]>mx)mx=s[k];}double Z=0;for(int k=0;k<p->m;k++)Z+=exp(s[k]-mx);int r=0;for(int k=0;k<p->m;k++){Ls-=p->s[k]/tn*(s[k]-mx-log(Z));r+=s[k]>s[p->y];}t1+=r<1;t5+=r<5;}printf("round %d: share loss %.4f, its pick 1st %.1f%% top5 %.1f%% (%ld exam boards, %ld practice) %.0fs\n",e+1,Ls/te,100.*t1/te,100.*t5/te,te,tr,SEC);fflush(stdout);}
  FILE*F=fopen(a[4],"wb");fwrite(N,sizeof*N,1,F);fclose(F);return 0;}
 // val8 in.bin,.. rounds out.net : the judge learns from who won. INIT=start or H=neurons for a fresh one
 if(!strcmp(a[1],"val8")){long n=0;R8*D=0;char*f=strtok(a[2],",");for(;f;f=strtok(0,",")){FILE*F=fopen(f,"rb");fseek(F,0,2);long k=ftell(F)/sizeof(R8);rewind(F);D=realloc(D,(n+k)*sizeof(R8));fread(D+n,sizeof(R8),k,F);fclose(F);n+=k;}float LR=getenv("LR")?atof(getenv("LR")):.0005;
  long tr=0,te=0;R8*T=malloc((n/10+1000)*sizeof(R8));for(long i=0;i<n;i++){if(D[i].g%20==7&&te<n/10)T[te++]=D[i];else D[tr++]=D[i];}for(long i=tr-1;i>0;i--){long j=(((uint64_t)rnd()<<16)^rnd())%(i+1);R8 t=D[i];D[i]=D[j];D[j]=t;}
  Net*N=calloc(1,sizeof*N),*m=calloc(1,sizeof*N),*u=calloc(1,sizeof*N),*gr=calloc(1,sizeof*N);if(getenv("INIT"))*N=*loadn(getenv("INIT"));else{N->H=atoi(getenv("H"));for(int i=0;i<768;i++)for(int j=0;j<N->H;j++)N->w[i][j]=((rnd()%2001)/1000.-1)*.08;for(int j=0;j<N->H;j++){N->b[j]=.1;N->v[j]=((rnd()%2001)/1000.-1)*.15;}}int Hn=N->H,E=atoi(a[3]);long st=0;const int BS=512;
  for(int e=-1;e<E;e++){float lr=LR*(e>=E*2/3?.1:e>=E/3?.4:1);if(e>=0)for(long s=0;s+BS<=tr;s+=BS){memset(gr,0,sizeof*gr);for(int z=0;z<BS;z++){R8*p=D+s+z;float h[128];float o=fwd(N,p->x,p->n,h),y=(p->r+1)*.5,d=1/(1+expf(-o))-y,t[128];gr->c+=d;for(int j=0;j<Hn;j++){t[j]=h[j]>0?d*N->v[j]:0;if(h[j]>0)gr->v[j]+=d*h[j];gr->b[j]+=t[j];}for(int i=0;i<p->n;i++){float*w=gr->w[p->x[i]];for(int j=0;j<Hn;j++)w[j]+=t[j];}}
    st++;float c1=1-powf(.9,st),c2=1-powf(.999,st),k=lr*sqrtf(c2)/c1;
    #define XV(o) (o->v)
    #define XK(o) (&o->c)
    for(int ii=0;ii<768;ii++)UP(XW,Hn) UP(XB,Hn) UP(XV,Hn) UP(XK,1)}
   double l=0;long ok1=0,dec=0;for(long i=0;i<te;i++){float h[128];float o=fwd(N,T[i].x,T[i].n,h);double d=1/(1+exp(-o))-(T[i].r+1)*.5;l+=d*d;if(T[i].r){dec++;ok1+=(o>0)==(T[i].r>0);}}printf("round %d: exam loss %.4f, right about the winner %.1f%% (%ld won boards, %ld practice) %.0fs\n",e+1,l/te,100.*ok1/dec,dec,tr,SEC);fflush(stdout);}
  FILE*F=fopen(a[4],"wb");fwrite(N,sizeof*N,1,F);fclose(F);return 0;}
 #undef UP
 #undef XW
 #undef XU
 #undef XB
 #undef XC
 if(!strcmp(a[1],"train")){long cap=c>6?atol(a[6]):100000000,n=0;R6*D=0;char*f=strtok(a[2],",");for(;f;f=strtok(0,",")){FILE*F=fopen(f,"rb");fseek(F,0,2);long k=ftell(F)/sizeof(R6);rewind(F);D=realloc(D,(n+k)*sizeof(R6));fread(D+n,sizeof(R6),k,F);fclose(F);n+=k;}
  long tr=0,te=0;R6*T=malloc((n/10+1000)*sizeof(R6));for(long i=0;i<n;i++)if(D[i].g%20==7&&te<n/10)T[te++]=D[i];else D[tr++]=D[i];for(long i=tr-1;i>0;i--){long j=(((uint64_t)rnd()<<16)^rnd())%(i+1);R6 t=D[i];D[i]=D[j];D[j]=t;}if(tr>cap)tr=cap;
  Pol*N=calloc(1,sizeof*N),*m=calloc(1,sizeof*N),*u=calloc(1,sizeof*N),*gr=calloc(1,sizeof*N);int Hn=N->H=atoi(a[3]);for(int i=0;i<768;i++)for(int j=0;j<Hn;j++)N->w[i][j]=((rnd()%2001)/1000.-1)*.1;for(int j=0;j<Hn;j++)N->b[j]=.1;for(int i=0;i<4096;i++)for(int j=0;j<Hn;j++)N->u[i][j]=((rnd()%2001)/1000.-1)*.05;
  if(getenv("INIT")){Pol*I=loadp(getenv("INIT"));*N=*I;}
  int E=atoi(a[4]);long st=0;const int BS=512;
  #define TEST(tag,Tr) {long t1=0,t3=0,t5=0,t10=0;double L=0,mvs=0;for(long i=0;i<te;i++){R6*p=T+i;float h[128],s[80],mx=-1e9;hid(N,p->x,p->n,h);for(int k=0;k<p->m;k++){s[k]=scr(N,h,p->l[k]);if(s[k]>mx)mx=s[k];}double Z=0;for(int k=0;k<p->m;k++)Z+=exp(s[k]-mx);L-=s[p->y]-mx-log(Z);int r=0;for(int k=0;k<p->m;k++)r+=s[k]>s[p->y];t1+=r<1;t3+=r<3;t5+=r<5;t10+=r<10;mvs+=p->m;}printf("%s: loss %.3f, teacher's pick is its 1st %.1f%%, in its top 3 %.1f%%, top 5 %.1f%%, top 10 %.1f%% (%ld new boards, %.1f moves each) %.0fs\n",tag,L/te,100.*t1/te,100.*t3/te,100.*t5/te,100.*t10/te,te,mvs/te,SEC);fflush(stdout);}
  TEST("before",0)
  for(int e=0;e<E;e++){double L=0;long t1=0;float lr=.0015*(e>=E*2/3?.1:e>=E/3?.4:1);for(long s=0;s+BS<=tr;s+=BS){memset(gr,0,sizeof*gr);for(int z=0;z<BS;z++){R6*p=D+s+z;float h[128],sc[80],mx=-1e9;hid(N,p->x,p->n,h);int bi=0;for(int k=0;k<p->m;k++){sc[k]=scr(N,h,p->l[k]);if(sc[k]>mx){mx=sc[k];bi=k;}}t1+=bi==p->y;float Z=0;for(int k=0;k<p->m;k++)Z+=sc[k]=expf(sc[k]-mx);float t[128]={0};for(int k=0;k<p->m;k++){float d=sc[k]/Z-(k==p->y);if(k==p->y)L-=logf(sc[k]/Z+1e-9);float*U=N->u[p->l[k]],*G=gr->u[p->l[k]];gr->c[p->l[k]]+=d;for(int j=0;j<Hn;j++){G[j]+=d*h[j];t[j]+=d*U[j];}}for(int j=0;j<Hn;j++)if(h[j]<=0)t[j]=0;for(int j=0;j<Hn;j++)gr->b[j]+=t[j];for(int i=0;i<p->n;i++){float*w=gr->w[p->x[i]];for(int j=0;j<Hn;j++)w[j]+=t[j];}}
    if(getenv("SNAP")&&(st==0||st==8||st==32||st==128||st==512||st==2048||st==8192)){char zz[200];sprintf(zz,"%s_%ld.pol",getenv("SNAP"),st*BS);FILE*F=fopen(zz,"wb");fwrite(N,sizeof*N,1,F);fclose(F);sprintf(zz,"after %ld boards",st*BS);TEST(zz,0)}
    st++;float c1=1-powf(.9,st),c2=1-powf(.999,st),k=lr*sqrtf(c2)/c1;
    #define UP(X,K) {float*x=X(N),*q1=X(m),*q2=X(u),*g=X(gr);for(int i=0;i<K;i++){float G=g[i]/BS;q1[i]=.9f*q1[i]+.1f*G;q2[i]=.999f*q2[i]+.001f*G*G;x[i]-=k*q1[i]/(sqrtf(q2[i])+1e-8f);}}
    #define XW(o) (o->w[ii])
    #define XU(o) (o->u[ii])
    #define XB(o) (o->b)
    #define XC(o) (o->c)
    for(int ii=0;ii<768;ii++)UP(XW,Hn) for(int ii=0;ii<4096;ii++)UP(XU,Hn) UP(XB,Hn) UP(XC,4096)}
   char tg[99];sprintf(tg,"round %d (practice: loss %.3f, 1st %.1f%%)",e+1,L/tr,100.*t1/tr);TEST(tg,0)}
  // for comparison: how often is the pick a taking move or the top move under a simple rule? (guess = 1 / number of moves)
  {double g1=0,g3=0,g5=0;for(long i=0;i<te;i++){int k=T[i].m;g1+=1./k;g3+=k<3?1:3./k;g5+=k<5?1:5./k;}printf("pointing at random: 1st %.1f%%, top 3 %.1f%%, top 5 %.1f%%; learned from %ld boards\n",100*g1/te,100*g3/te,100*g5/te,tr);}
  FILE*F=fopen(a[5],"wb");fwrite(N,sizeof*N,1,F);fclose(F);return 0;}
 if(!strcmp(a[1],"point")){fen(&q,a[2]);CURP=loadp(a[3]);M o[256];float s[256];int n=legal(&q,o);rankm(&q,o,s,n);double Z=0;for(int i=0;i<n;i++)Z+=exp(s[i]-s[0]);printf("%d moves:",n);for(int i=0;i<n;i++)printf(" %c%c%c%c %.1f%%",'a'+(o[i].f&7),'1'+(o[i].f>>4),'a'+(o[i].t&7),'1'+(o[i].t>>4),100*exp(s[i]-s[0])/Z);puts("");return 0;}
 if(!strcmp(a[1],"look")){fen(&q,a[2]);Pl A=pl(a[3]);M b[256];int s;LK=0;int k=rt(&A,&q,b,&s);printf("%s score %d, %d best:",a[3],s,k);for(int i=0;i<k&&i<8;i++)printf(" %c%c%c%c",'a'+(b[i].f&7),'1'+(b[i].f>>4),'a'+(b[i].t&7),'1'+(b[i].t>>4));printf(" (%ld looked at)\n",LK);return 0;}
 int OP=getenv("OPEN")?atoi(getenv("OPEN")):0;static int DN[100000];int dn=0;Pl A=pl(a[2]),Q=pl(a[3]);int G=atoi(a[4]),w=0,d=0,l=0,g=0;long len=0,kA=0,nA=0,kQ=0,nQ=0;for(;g<G&&SEC<atof(a[5]);g++){init(&q);int s=g&1?-1:1,res=0,p,run=0,fd=0;static B st;if(OP){if(!(g&1))for(;;){init(&st);int i=0;for(;i<OP;i++){M z[256];int n=legal(&st,z);if(!n)break;mk(&st,z[rnd()%n]);}M z[256];if(i==OP&&legal(&st,z)&&!chk(&st)&&abs(quiet(&st,-1000000,1000000,0))<=100)break;}q=st;}for(p=0;p<400;p++){if(!fd){if(bk(&q,s)<=-5)run++;else run=0;if(run==3)fd=(p-2)/2+1;}M z[256];int n=legal(&q,z);if(!n){res=chk(&q)?-q.side:0;break;}if(q.half>=100||insuf(&q))break;H[p]=hsh(&q);if(rep(H,p)>2)break;LK=0;if(q.side==s){mk(&q,mv(&A,&q));kA+=LK;nA++;}else{mk(&q,mv(&Q,&q));kQ+=LK;nQ++;}}if(fd)DN[dn++]=fd;len+=p;res*=s;w+=res>0;d+=!res;l+=res<0;}
 printf("%s v %s: W %d D %d L %d of %d, avg %ld half-moves, boards a move %ld v %ld, %.0fs\n",a[2],a[3],w,d,l,g,len/(g?g:1),kA/(nA?nA:1),kQ/(nQ?nQ:1),SEC); qsort(DN,dn,4,cmpi);if(dn)printf("   first one a piece down in %d games, half of those by its move %d\n",dn,DN[dn/2]);}
