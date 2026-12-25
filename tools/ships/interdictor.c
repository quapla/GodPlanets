// Interdictor for GodPlanets: own design, drawn by ray marching. gcc -O3 -march=native -ffast-math -fopenmp ship.c -lm -o ship; ./ship N > out.rgba
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct{float x,y,z;}v3; typedef struct{float d;int m;}H;
static v3 V(float x,float y,float z){v3 r={x,y,z};return r;} static v3 add(v3 a,v3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);} static v3 mul(v3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
static float dot(v3 a,v3 b){return a.x*b.x+a.y*b.y+a.z*b.z;} static v3 nrm(v3 a){return mul(a,1/sqrtf(dot(a,a)+1e-12f));} static v3 cr(v3 a,v3 b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static float mx(float a,float b){return a>b?a:b;} static float mn(float a,float b){return a<b?a:b;} static float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static float smin(float a,float b,float k){float h=mx(k-fabsf(a-b),0)/k;return mn(a,b)-h*h*k*.25f;} static float smax(float a,float b,float k){return -smin(-a,-b,k);}
static float box(float x,float y,float z,float a,float b,float c,float r){x=fabsf(x)-a+r;y=fabsf(y)-b+r;z=fabsf(z)-c+r;float o=sqrtf(mx(x,0)*mx(x,0)+mx(y,0)*mx(y,0)+mx(z,0)*mx(z,0));return o+mn(mx(x,mx(y,z)),0)-r;}
static float fr(float x){return x-floorf(x);} static float hash(int a,int b,int c){unsigned h=a*374761393u+b*668265263u+c*2147483647u;h=(h^(h>>13))*1274126177u;return((h^(h>>16))&65535)/65535.f;}
static void put(H*h,float d,int m){if(d<h->d){h->d=d;h->m=m;}}
#define PI 3.14159265f
// a ring around the x axis with the cross-section a (along) x b (out), cut into n segments
static void ring(H*h,v3 p,float x0,float R,float a,float b,int n,float sw,int glow){
  float r=sqrtf(p.y*p.y+p.z*p.z),an=atan2f(p.z,p.y)/(2*PI)*n+sw,s=fr(an)-.5f,arc=2*PI*R/n,x=p.x-x0,o=r-R;
  float bev=smax(box(x,o,0,a,b,9,.02f),(fabsf(x)+fabsf(o))*.7071f-(a+b)*.60f,.02f);
  float gap=(.5f-fabsf(s))*arc-.018f; float seg=smax(bev,-gap,.012f);
  float pl=box(x,o-b,s*arc,a*.55f,.02f,arc*.30f,.008f); seg=mn(seg,pl);                       // armour plate outside
  float sl=box(x-a,o,s*arc,.02f,b*.38f,arc*.32f,.006f); seg=mx(seg,-sl); sl=box(x+a,o,s*arc,.02f,b*.38f,arc*.32f,.006f); seg=mx(seg,-sl);
  put(h,seg,1); put(h,box(x,o,0,a*.72f,b*.62f,9,.01f),2);
  if(glow){put(h,box(x,o+b+.004f,0,a*.34f,.012f,9,.004f),3);} }
static H map(v3 p){H h={1e9f,0};
  float r=sqrtf(p.y*p.y+p.z*p.z);
  // hull: eight-sided spindle
  float an=atan2f(p.z,p.y),k=PI/4,q=fabsf(fr(an/k)-.5f)*k; float oc=r*cosf(k*.5f-q)/cosf(0); // distance to the flat side
  float t=p.x, w; if(t<-.6f){float u=cl((t+2.05f)/1.45f,0,1);w=.055f+.215f*powf(u,.75f);} else if(t<1.05f) w=.27f+.05f*sinf(cl((t+.6f)/1.65f,0,1)*PI); else w=mx(.27f-.10f*(t-1.05f),.05f);
  float ey=p.y/1.12f; (void)ey;
  float hull=smax((oc-w)*.8f,fabsf(t+.32f)-1.73f,.05f);
  float gr=fabsf(fr(t*3.1f)-.5f)/3.1f; hull=mx(hull,-mx(gr-.010f,-(oc-w+.016f)));                                     // seams
  if(hull<.06f){int cx=(int)floorf(t*9),ca=(int)floorf(an/(PI/12)); float g=hash(cx,ca,3);                              // plates
    float fx=fabsf(fr(t*9)-.5f),fa=fabsf(fr(an/(PI/12))-.5f); if(g>.45f&&fx<.38f&&fa<.38f) hull-=.012f*(g-.2f);}
  put(&h,hull,1);
  // two bays on the flanks, lit inside
  for(int i=0;i<2;i++){float b=box(t-(.62f+.36f*i),p.y+.02f,fabsf(p.z)-.30f,.13f,.055f,.09f,.02f); if(h.d<-b){h.d=-b;h.m=4;}}
  // spine and keel
  put(&h,box(t-.35f,p.y-.31f,p.z,.62f,.05f,.055f,.02f),1); put(&h,box(t-.55f,p.y-.40f,p.z,.17f,.08f,.075f,.025f),1); put(&h,box(t-.42f,p.y-.425f,p.z,.05f,.016f,.08f,.004f),5);
  put(&h,box(t-.15f,p.y+.31f,p.z,.75f,.045f,.05f,.02f),2);
  // forked bow
  {float z=fabsf(p.z)-.105f-.03f*(t+1.9f),a=box(t+1.95f,p.y,z,.42f,.035f,.03f,.012f); put(&h,a,1); put(&h,box(t+2.36f,p.y,z,.03f,.022f,.018f,.006f),3);}
  // rings
  ring(&h,p,.10f,1.06f,.125f,.085f,16,0,1); ring(&h,p,-.78f,.62f,.075f,.055f,12,.5f,1);
  // struts, swept
  for(int i=0;i<4;i++){float a=PI/4+i*PI/2,c=cosf(a),s=sinf(a),u=p.y*c+p.z*s,v=-p.y*s+p.z*c;
    float x=t-(.42f-.32f*cl((u-.25f)/.8f,0,1)); put(&h,box(x,u-.63f,v,.10f-.045f*cl(u,0,1),.38f,.028f,.012f)*.85f,1); put(&h,box(x+.03f,u-.63f,v,.012f,.33f,.034f,.004f)*.85f,3);
    x=t+(.62f+.18f*cl((u-.2f)/.4f,0,1)); put(&h,box(x,u-.40f,v,.045f,.20f,.02f,.008f)*.85f,1);}
  // guns on the large ring: six
  for(int i=0;i<6;i++){float a=PI/2+i*PI/3,c=cosf(a),s=sinf(a),u=p.y*c+p.z*s-1.17f,v=-p.y*s+p.z*c; put(&h,box(t-.10f,u,v,.055f,.035f,.045f,.015f),2); put(&h,box(t+.06f,u+.004f,fabsf(v)-.018f,.13f,.007f,.007f,.003f),1);}
  // six engines
  for(int i=0;i<6;i++){float a=i*PI/3+PI/6,y=p.y-.235f*cosf(a),z=p.z-.235f*sinf(a),e=sqrtf(y*y+z*z),x=t-1.42f; float rad=.095f+.030f*cl(x/.3f,-1,1);
    float sh=smax((e-rad),fabsf(x)-.30f,.02f); float in=mx(e-rad+.022f,-(x-.10f)); sh=mx(sh,-in); put(&h,sh*.9f,1); put(&h,mx(e-rad+.024f,fabsf(x-.10f)-.012f),6);
    float rg=mx(fabsf(e-rad-.006f)-.012f,fabsf(fr(x*9)-.5f)/9-.012f); put(&h,mx(rg,fabsf(x)-.24f)*.9f,2);}
  return h;}
static v3 grad(v3 p){float e=.0012f;H a=map(V(p.x+e,p.y-e,p.z-e)),b=map(V(p.x-e,p.y-e,p.z+e)),c=map(V(p.x-e,p.y+e,p.z-e)),d=map(V(p.x+e,p.y+e,p.z+e));return nrm(V(a.d-b.d-c.d+d.d,-a.d-b.d+c.d+d.d,-a.d+b.d-c.d+d.d));}
static float march(v3 o,v3 d,float tm,H*h,int n){float t=0;for(int i=0;i<n;i++){*h=map(add(o,mul(d,t)));if(h->d<.0009f)return t;t+=h->d*.8f;if(t>tm)return -1;}return h->d<.004f?t:-1;}
int main(int c,char**v){int N=atoi(v[1]);float ya=c>2?atof(v[2]):.62f,pi=c>3?atof(v[3]):.30f; float*O=calloc(N*N*4,4);
  v3 f=V(sinf(ya)*cosf(pi),-sinf(pi),-cosf(ya)*cosf(pi)); f=nrm(f); v3 R=nrm(cr(f,V(0,1,0))),U=cr(R,f); v3 l1=nrm(V(-.55f,.75f,.55f)),l2=nrm(V(.8f,-.1f,.35f));
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){float sx=(x+.5f-N*.5f)/N*4.25f-.02f,sy=(N*.5f-y-.5f)/N*4.25f; v3 o=add(add(mul(R,sx-.18f*R.x),mul(U,sy)),mul(f,-5)); H h; float t=march(o,f,10,&h,260); float*q=O+4*(y*N+x);
    float col[3]={0,0,0},al=0;
    if(t>0){v3 p=add(o,mul(f,t)),n=grad(p); int m=h.m; float ao=0,s=1; for(int i=1;i<6;i++){float e=.03f*i*i*.6f+.01f;ao+=s*(e-map(add(p,mul(n,e))).d);s*=.62f;} ao=cl(1-2.1f*ao,0.08f,1);
      H g; float sh=march(add(p,mul(n,.012f)),l1,5,&g,90)>0?.12f:1; float d1=mx(dot(n,l1),0)*sh,d2=mx(dot(n,l2),0); v3 hv=nrm(add(l1,mul(f,-1))); float sp=powf(mx(dot(n,hv),0),38)*sh,rim=powf(1-fabsf(dot(n,f)),3);
      int a=(int)floorf(p.x*9),b=(int)floorf(atan2f(p.z,p.y)*6); float tone=.86f+.22f*hash(a,b,m); float base[3]={.60f,.66f,.76f}; if(m==2){base[0]=.25f;base[1]=.28f;base[2]=.36f;}
      float am=.20f+.13f*n.y; for(int k=0;k<3;k++){float lc[3]={1.02f,1.f,.95f},bc[3]={.42f,.40f,.85f}; col[k]=base[k]*tone*((d1*1.45f*lc[k]+d2*.42f*bc[k])*(.45f+.55f*ao)+am*ao)+sp*.55f+rim*.16f*bc[k];}
      float ri=sqrtf(p.y*p.y+p.z*p.z); float gl=mx(0,1-fabsf(ri-.86f)/.14f)*mx(0,1-fabsf(p.x-.1f)/.3f)*.35f; col[0]+=gl*.35f;col[1]+=gl*.30f;col[2]+=gl;   // light of the ring on its surroundings
      if(m==3){col[0]=.46f;col[1]=.36f;col[2]=1.5f;} if(m==4){col[0]=.85f*ao+.1f;col[1]=.70f*ao+.08f;col[2]=.42f*ao+.06f;} if(m==5){col[0]=.95f;col[1]=.88f;col[2]=.62f;} if(m==6){col[0]=.75f;col[1]=1.05f;col[2]=1.35f;} al=1;}
    // the field: a faint skin inside the large ring, in front of what lies behind
    {float a=(.10f-o.x)/f.x; v3 p=add(o,mul(f,a)); float ri=sqrtf(p.y*p.y+p.z*p.z); if(ri<.965f&&(t<0||a<t)){float an=atan2f(p.z,p.y); float w=.5f+.5f*sinf(ri*42-an*3); float k=(.10f+.22f*powf(ri/.965f,5))*(.65f+.35f*w); col[0]=col[0]*(1-k)+.50f*k;col[1]=col[1]*(1-k)+.42f*k;col[2]=col[2]*(1-k)+1.05f*k; if(al<1){col[0]=.50f;col[1]=.42f;col[2]=1.f;al=k;}}}
    for(int k=0;k<3;k++){float z=mx(col[k],0); z=z/(1+z*.18f)*1.08f; q[k]=powf(cl(z,0,1),1/1.35f);} q[3]=al;}
  for(int i=0;i<N*N;i++){unsigned char b[4];for(int k=0;k<4;k++)b[k]=(unsigned char)(cl(O[4*i+k],0,1)*255+.5f);fwrite(b,1,4,stdout);} return 0;}
