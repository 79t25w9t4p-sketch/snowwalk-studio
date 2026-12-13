#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#include <vector>
#include <random>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <simd/simd.h>
using namespace std;
using V=simd_float3;
using B=simd_uchar4;
using I=simd_int3;
const float kPi=3.141592654f;
float clamp1(float x){return min(1.f,max(0.f,x));}
float sm(float a,float b,float x){x=clamp1((x-a)/(b-a));return x*x*(3-2*x);}
float fr(float x){return x-floorf(x);}
float sq(float x){return x*x;}
V white(float v){return {v,v,v};}
template<class T>T mix(T a,T b,float f){return a+(b-a)*f;}
float dot3(V a,V b){return simd_dot(a,b);}
V cross3(V a,V b){return simd_cross(a,b);}
V unit(V a){return simd_normalize(a);}
B pack(V v){v=simd_clamp(v,white(0),white(255));return B{(unsigned char)v.z,(unsigned char)v.y,(unsigned char)v.x,255};}
V rgb(B b){return V{(float)b.z,(float)b.y,(float)b.x};}
NSURL *url(const char* p){return [NSURL fileURLWithPath:[NSString stringWithUTF8String:p]];}
struct Map{
 int w,h;vector<B>a;
 void load(const char *p){
 auto src=CGImageSourceCreateWithURL((__bridge CFURLRef)url(p),0);if(!src)abort();
 auto im=CGImageSourceCreateImageAtIndex(src,0,0); w=(int)CGImageGetWidth(im);h=(int)CGImageGetHeight(im);a.resize(w*h);
 CGColorSpaceRef cs=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
 auto c=CGBitmapContextCreate(a.data(),w,h,8,w*4,cs,(uint32_t)kCGBitmapByteOrder32Little|(uint32_t)kCGImageAlphaPremultipliedFirst);
 CGContextDrawImage(c,CGRectMake(0,0,w,h),im);CGContextRelease(c);CGColorSpaceRelease(cs);CGImageRelease(im);CFRelease(src);
 fprintf(stderr,"%s = %d x %d\n",p,w,h);}
 V sample(float x,float y)const{
 x=min(float(w)-1.001f,max(0.f,x));y=min(float(h)-1.001f,max(0.f,y));
 int ix=(int)x,iy=(int)y;float u=x-ix,v=y-iy; const B*b=&a[iy*w+ix];
 return mix(mix(rgb(*b),rgb(b[1]),u),mix(rgb(b[w]),rgb(b[w+1]),u),v);}
 V tile(float x,float y)const{return sample(fr(x)*(w-1),fr(y)*(h-1));}
} school,stone,grit;
float rn[1024][1024];
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float a=x-i,b=y-j;
 a=a*a*(3-2*a);b=b*b*(3-2*b);
 float *p=rn[j&1023],*q=rn[(j+1)&1023];
 return mix(mix(p[i&1023],p[(i+1)&1023],a),mix(q[i&1023],q[(i+1)&1023],a),b);
}
struct Cam{
 V pos,ax,ay,dir;
 float t,motion,step;
};
int W=1080,H=1920;float f=1300;
Cam camera(float t){
 float phase=3.14159265f*(1.81f*t+.057f*sinf(2.18f*t)-.122f*sm(5,7,t)+.14f*sm(10,14,t));
 float walk=1-.44f*sm(14.65,16.1,t);
 float x=3.7f-1.033f*t+.024f*sinf(phase*2+.12f)+.09f*sinf(t*1.22f);
 float z=-1.76f+.23f*sm(2,5,t)-.30f*sm(8,12,t)+.044f*cosf(phase)+.047f*sinf(t*2.06f);
 float y=.87f+1.366f+.217f*sm(.21f,3.83f,t)-.020f*cosf(phase*2-.68f)*walk+.008f*sinf(3.9f*t)+.055f*sm(10,14,t);
 float yaw=-72+73*sm(.41,4.53,t)+7*sm(3.94,6.75,t)-49*sm(5.43,13.26,t)+1.78f*sm(13,16.2,t);
 float pitch=-43.4f+41.8f*sm(.82,4.15,t)-2.35f*sm(4.01,6.4,t)+5.7f*sm(6.2,9.1,t)-12.6f*sm(8.95,12.9,t)+16.85f*sm(12.64f,15.77f,t);
 float roll=.88f-2.36f*sm(.47,3.43,t)+2.08f*sm(3.48,5.98,t)-1.72f*sm(6.2,10.15,t)+1.66f*sm(10.5,13.9,t)-.73f*sm(13.98,16,t);
 yaw+=.41f*sinf(phase+.28f)*walk+.28f*sinf(t*3.09f)+.17f*noise(9*t,2.71);
 pitch+=(-.29f*cosf(phase*2-.8f)+.115f*sinf(phase+.8f))*walk+.176f*sinf(4.92f*t)+.24f*noise(t*2.15f,11)+.103f*noise(t*10.5f,20);
 roll+=.41f*sinf(phase-.16f)*walk+.266f*sinf(2.4f*t)+.14f*noise(6.2*t,9.43);
 yaw*=kPi/180;pitch*=kPi/180;roll*=kPi/180;
 V dir={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)},a={cosf(yaw),0,-sinf(yaw)},b=cross3(dir,a);
 return Cam{V{x,y,z},a*cosf(roll)+b*sinf(roll),b*cosf(roll)-a*sinf(roll),dir,t,walk,phase};
}
#include "inscription.inc"
#include "lakeside.inc"
#include "campus.inc"
struct Frame{
 Cam cam;
 vector<float> zbuf;
 vector<V> col;
 Frame():zbuf(W*H),col(W*H){}
 V project(V p)const{
   V v=p-cam.pos;float z=dot3(cam.dir,v);return V{W*.5f+dot3(cam.ax,v)*f/z,H*.5f-dot3(cam.ay,v)*f/z,z};}
 void env(int row){
  V off=cam.dir+cam.ay*((.5f*H-row-.5f)/f);
  V eye=cam.pos;
  for(int j=0;j<W;j++){
   int n=row*W+j;
   V d=off+cam.ax*((j+.5f-W*.5f)/f);
   float t0=d.y<0?(.87f-eye.y)/d.y:9999;
   V p=eye+d*t0;
   if(t0<35&&p.x>-15.25f&&p.z<0.f){
    col[n]=pavement(p.x,p.z,true);zbuf[n]=t0;continue;}
   float tw=d.y<0?(lake-eye.y)/d.y:9999;
   V q=eye+d*tw;
#include "banks.inc"
   if(tw<75&&q.z<shore){
    col[n]=water(q.x,q.z,d,cam.t);zbuf[n]=tw;continue;}
   float forward=max(d.z,.02f);
   float td=(wall-eye.z)/forward;V r=eye+d*td;
   float u=FL*r.x/wall,v=1155-(r.y-L)*FL/wall;
   col[n]=mix(back(u,v),V{199,209,219},.052f);zbuf[n]=td;
  }
 }
 void tri(V a,V b,V c,V A,V B0,V C){
   if(min({a.z,b.z,c.z})<.025f)return;
   int x0=max(0,(int)floorf(min({a.x,b.x,c.x}))),x1=min(W-1,(int)max({a.x,b.x,c.x}));
   int y0=max(0,(int)floorf(min({a.y,b.y,c.y}))),y1=min(H-1,(int)max({a.y,b.y,c.y}));
   if(x1<x0||y1<y0)return;
   V U=b-a,T=c-a;float det=U.x*T.y-T.x*U.y;
   if(fabsf(det)<1.e-5f)return;
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
     float dx=x+.5f-a.x,dy=y+.5f-a.y;
     float l=(dx*T.y-dy*T.x)/det,h=(dy*U.x-dx*U.y)/det;
     if(l<-.00001||h<-.00001||l+h>1.00001)continue;
     int n=y*W+x;float t=a.z+U.z*l+T.z*h;
     if(t>=zbuf[n])continue;
     col[n]=A+(B0-A)*l+(C-A)*h;zbuf[n]=t;
   }
 }
 void line(V a,V b,float rad,V color,float feather=.62f){
  V p=project(a),q=project(b);
  if(min(p.z,q.z)<.08f)return;
  V u=q-p;float l=1/(1.e-7f+u.x*u.x+u.y*u.y);
  float R=f*rad/min(p.z,q.z)+feather;
  int x0=max(0,int(min(p.x,q.x)-R)),y0=max(0,int(min(p.y,q.y)-R));
  int x1=min(W-1,int(max(p.x,q.x)+R)),y1=min(H-1,int(max(p.y,q.y)+R));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   float dx=x+.5f-p.x,dy=y+.5f-p.y,along=clamp1((dx*u.x+dy*u.y)*l);
   float z=p.z+u.z*along;int n=y*W+x;
   if(zbuf[n]<z-.002f)continue;
   float dist=sqrtf(sq(dx-along*u.x)+sq(dy-along*u.y));
   float alpha=clamp1((rad*f/z-dist)/feather+.5f);
   if(alpha>0){col[n]=mix(col[n],color,alpha);if(alpha>.46f)zbuf[n]=z;}
  }
 }
 void post(int i){
   V O=base(i);
   float cy=.855f;
   struct Ring{float y,r,g;};
   const Ring section[]={{-.01,.089,.55},{.015,.087,.63},{.06,.086,.71},{.181,.085,.88},{.43,.084,1},{.661,.083,1.04},{.684,.081,.93},{.693,.072,.7},{.705,.072,.81},{.716,.084,1.05},{.806,.084,1.02},{.828,.081,1.18},{.849,.058,1.42},{.86,.0,1.57},{.863,.0,1.57}};
   int S=48;
   V last[49],shade[49];int count=0;
   auto ring=[&](float y,float rad,float g,bool snow){
    V vertex[49],tone[49];
    for(int j=0;j<=S;j++){
     float theta=j*2*kPi/S+.17f,x=cosf(theta),z=sinf(theta);
     float rr=rad/(powf(powf(abs(x),5)+powf(abs(z),5),.2f));
     V p=O+V{x*rr,y,z*rr};
     float chip=noise(170*p.x,150*p.z);
     if(snow)p.y+=.003f*chip+.0025f*noise(82*p.x,67*p.z);
     vertex[j]=project(p);
     float bright=(157-18*x+15*z+5*chip)*g;
     tone[j]=snow?frost*g+white(chip*4):V{bright*.974f,bright,bright*1.03f};
    }
    if(count)for(int j=0;j<S;j++){
     tri(last[j],vertex[j],last[j+1],shade[j],tone[j],shade[j+1]);
     tri(vertex[j+1],last[j+1],vertex[j],tone[j+1],shade[j+1],tone[j]);}
    for(int j=0;j<=S;j++){last[j]=vertex[j];shade[j]=tone[j];}
    count++;
   };
   for(auto r:section)ring(r.y,r.r,r.g,false);
   count=0;ring(.818,.079,.77,true);ring(.828,.086,.88,true);ring(.851,.074,.99,true);ring(.863,.052,1.03,true);ring(.87,0,1.045,true);
   V T=project(O+V{0,cy,0}),P=project(O);
   if(min(T.z,P.z)<.18)return;
   float maxr=.15f*f/min(T.z,P.z);
   for(int y=max(0,(int)(min(T.y,P.y)-maxr));y<=min(H-1,(int)(max(T.y,P.y)+maxr));y++)
   for(int x=max(0,(int)(min(T.x,P.x)-maxr));x<=min(W-1,(int)(max(T.x,P.x)+maxr));x++){
    int n=y*W+x;
    V p=cam.pos+zbuf[n]*(cam.dir+cam.ax*((x+.5f-W*.5f)/f)+cam.ay*((H*.5f-y-.5f)/f))-O;
    if(p.y<.001f||p.y>.818||max(abs(p.x),abs(p.z))>.096f)continue;
    float a=dot3(p,V{1,0,.73f}),b=p.y;
    float fine=grit.tile(2.1f*a,1.72f*b).y;
    float tx=15*noise(a*94,b*86)+.24f*(fine-110)+noise(a*36,6*b)*9;
    col[n]+=white(tx);
    col[n]*=1-.22f*sm(.19f,.02f,b+noise(a*78,b*27)*.055f);
   }
 }
 void chain(int i){
  V a=base(i),b=base(i+1);V dir=unit(b-a);
  a+=dir*.075f;b-=dir*.075f;
  auto catenary=[&](float u){return mix(a,b,u)+V{0,.687f-1.062f*u*(1-u),0};};
  const int N=47;
  for(int j=0;j<N;j++){
    float s=(j+.5f)/N;V center=catenary(s);
    V pos=project(center);
    if(pos.z<.16||abs(pos.x-W*.5f)>W*.5f+f*.126f/pos.z||abs(pos.y-H*.5f)>H*.5f+f*.126f/pos.z)continue;
    V side=unit(catenary(s+.001f)-catenary(s-.001f)),perp=unit(cross3(side,V{0,1,0}));
    float tilt=(j%2==1?.39:1.92)+.19f*sinf(j*.55f+i);
    V axis=cosf(tilt)*cross3(perp,side)+sinf(tilt)*perp;
    float scale=simd_length(catenary(s+.5f/N)-catenary(s-.5f/N));
    V previous;
    for(int k=0;k<=16;k++){
      float th=2*kPi*k/16;
      V pt=center+side*(.683f*scale*cosf(th))+axis*(.0145f*sinf(th));
      if(k){
        V edgeCol={99,104,105};
        line(previous,pt,.0054f,edgeCol);
        V light=white(161+19*axis.y*sinf(th)+10*cosf(th)+12*sinf(i*33+j*12)+15);
        V off={0,.00155f,-.0019f};
        line(previous+off,pt+off,.00365f,light,1.02f);}
      previous=pt;
    }
  }
 }
 void people(){
  for(int j=0;j<3;j++){
    float x=(j==0?-3.2f+.88f*cam.t:15.85f-.76f*cam.t+(j-1)*.96f);
    float z=38.62f+j*.11f;
    float phase=cam.t*5.42f+j*1.67f;
    float bob=.022f*cosf(phase*2);
    V O={x,-.045f,z},hip=O+V{0,.79f+bob,0},head=hip+V{0,.793f,0};
    V coat=j==0?V{50,55,62}:j==1?V{148,136,122}:V{59,65,72};
    V boot={48,51,54};
    for(float m:{1.f,-1.f}){
     V foot=O+V{m*.303f*sinf(phase),.065f+.128f*max(0.f,m*cosf(phase)),m*.075f};
     V knee=mix(foot,hip,.51f)+V{(j==0?.079f:-.079f),.015f,0};
     line(hip,knee,.094f,boot);line(knee,foot,.067f,boot);line(foot,foot+V{j==0?.088f:-.088f,0,0},.063f,white(87));}
    line(hip,head-V{0,.32f,0},.209f,coat);line(head,head-V{0,.113f,0},.132f,white(46));
    line(hip+V{0,.45f,-.14f},hip+V{-.18f*sinf(phase),.014f,-.135f},.083f,coat*.93f);
    if(j==0||j==2){
     V U=head+V{.07f,.34f,0};
     line(hip+V{.1f,.27f,-.1f},U,.021f,white(85));
     for(int k=-18;k<=18;k++){
      float q=k/18.f;V col0=j==0?V{128,55,50}:V{60,68,84};
      line(U+V{q*.535f,-.18f,0},U+V{q*.535f,.069f-.249f*q*q,0},.028f,col0*(1.02f-.12f*q));}
     line(U+V{-.40f,-.058f,-.04f},U+V{.40f,-.058f,-.04f},.009f,white(185));
    }
  }
 }
};
#include "pavilion.inc"
#include "material.inc"
#include "architect.inc"
#include "garden.inc"
#include "courtyard.inc"
struct Flake{V p;float radius,speed,phase,trans,drift;};
vector<Flake> flakes;
void init(){
 mt19937 gen(27190);auto r=[&](){return (gen()>>8)*(1.f/16777216.f);};
 for(auto &row:rn)for(auto &v:row)v=r()*2-1;
 for(int i=0;i<152000;i++){
   bool close=i<54800;
   V p=close?V{r()*28-15,r()*14-1.2f,r()*16-7}:V{r()*56-30,r()*39-2,r()*40-1};
   flakes.push_back({p,(.00148f+.0044f*sq(r()))*(close?1:1.27f),.62f+r()*.85f,6.28f*r(),.51f+.44f*r(),.67f+r()*.54f});
 }
 buildCampus();initInscription();
 auto texture=[](Map& m, int w,int h, int k){
   m.w=w;m.h=h;m.a.resize(w*h);
   dispatch_apply(h,dispatch_get_global_queue(0,0),^(size_t row){
     for(int x=0;x<w;x++){
       float y=(float)row,U=x/float(w),T=y/float(h);
       float patch=noise(U*12,T*15), detail=noise(U*270,T*230), grain=noise(U*710,T*738);
       V c;
       if(k<3){
         float top=.28f+.061f*noise(U*15,k*7.1f)+.022f*noise(U*79,k*32.1f);
         float tree=sm(top-.009f,top+.015f,T);
         V canopy=V{58,74,63}+white(patch*24+detail*23+grain*11);
         V sky=V{204,215,225}+white(patch*8);
         c=mix(sky,canopy,tree);
         if(k==1)c=canopy;
       }else if(k==3)c=V{105,93,78}+white(patch*13+detail*18+grain*7+19*noise(U*230,T*11));
       else if(k==4)c=V{130,133,130}+white(patch*12+detail*14+grain*8);
       else c=V{109,113,116}+white(patch*18+detail*31+grain*15);
       m.a[row*w+x]=pack(c);
     }
   });
 };
 texture(school,1179,1450,0);texture(canopy,2160,1700,1);texture(roofline,1179,1300,2);
 texture(bark,768,768,3);texture(stone,768,768,4);texture(grit,768,768,5);
}
void snowfall(Frame&fr0){
 Cam cam=fr0.cam;float t=cam.t;
 float wind=.207f*t+1.5f*sm(5.7f,9.32f,t)+.123f*sinf(t*1.53f);
 float windV=.207f+.19f*cosf(t*1.53f)+2.47f*clamp1((t-5.7f)/3.62f)*clamp1((9.32f-t)/3.62f);
 for(int i=0;i<(int)flakes.size();i++){
  const Flake &s=flakes[i];float a=s.phase+t*(1.72f+s.speed);
  V p=s.p;
  p.x+=wind*s.drift+.116f*sinf(a)+.153f*sinf(a*.47f);
  if(i<54800 && p.x>6)p.x-=28;
  p.y-=t*s.speed+.051f*sinf(a*1.382f);
  while(p.y< -1.2f)p.y+=(i<54800?14.f:39.f);
  p.z+=.221f*cosf(a*.78f)-t*.07f;
  if(p.z>18.6f&&p.z<24.5f&&p.y<deck+2.82f&&std::abs(p.x)<2.74f)continue;
  if(p.y<lake|| (p.z<0&&p.y<.87f))continue;
  V uv=fr0.project(p);float z=uv.z;
  if(z<.16f||uv.x< -80||uv.x>W+80||uv.y< -80||uv.y>H+80)continue;
  V vel={windV*s.drift+.28f*cosf(a)+.16f*cosf(a*.47f),-s.speed-.139f*cosf(a*1.382f),-.07f-.41f*sinf(a*.78f)};
  V end=fr0.project(p+vel*.0105f);
  float dx=end.x-uv.x,dy=end.y-uv.y;
  float len=sqrtf(dx*dx+dy*dy+.0001f);
  float ux=dx/len,uy=dy/len;
  float solid=s.radius*f*(1.04f+.27f*sm(2.1,6.3,t))/z,defocus=max(0.f,1.f/z-.36f)*f*.00175f;
  float radius=sqrtf(solid*solid+defocus*defocus+.235f);
  float alpha=min(.91f,s.trans*(.939f+.059f*sinf(a*3.83f))*(solid+.09f)/(radius+.041f*len)*sm(.16,.45,z)*sm(36,8,z));
  if(alpha<.029f)continue;
  float ax=abs(dx)*.5f+radius*1.4f,ay=abs(dy)*.5f+radius*1.4f;
  int L=max(0,int(uv.x-ax)),R=min(W-1,int(uv.x+ax));
  int U=max(0,int(uv.y-ay)),D=min(H-1,int(uv.y+ay));
  V color={238,242,246};
  for(int y=U;y<=D;y++)for(int x=L;x<=R;x++){
   int k=y*W+x;if(z>fr0.zbuf[k])continue;
   float xx=x+.5f-uv.x,yy=y+.5f-uv.y;
   float along=xx*ux+yy*uy,perp=yy*ux-xx*uy;
   float dist=(sq(max(0.f,abs(along)-len*.317f))+sq(perp))/(radius*radius);
   float mask=sm(1.55f,.025f,dist);
   fr0.col[k]=mix(fr0.col[k],color,mask*alpha);
  }
 }
}
void render(Frame&buf,int idx,B*dst,int stride){
 float t=idx/30.f;buf.cam=camera(t);buf.cam.t=t;
 Frame *frame=&buf;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t row){frame->env((int)row);});
 architecture(buf,false);
 lakeView(buf);
 lakeRails(buf);
 courtyard(buf);
 walkTrees(buf);
 snowfall(buf);
 Cam c=buf.cam,next=camera(t+.0096f);
 float exposure=1.045f-.048f*sm(2.62,4.35,t)+.018f*sm(7,8.2,t)-.026f*sm(10.3f,14.65f,t);
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t row){
   int y=(int)row;
   for(int x=0;x<W;x++){
    int n=W*y+x;float z=frame->zbuf[n];
    V orig=frame->col[n],res=orig;
    float u=(x+.5f-W*.5f)/f,v=(H*.5f-y-.5f)/f;
    V ray=(c.dir+c.ax*u+c.ay*v)*z+c.pos-next.pos;
    float scale=f/max(.05f,dot3(next.dir,ray));
    float vx=dot3(next.ax,ray)*scale-f*u,vy=f*v-dot3(next.ay,ray)*scale;
    float len=min(24.f,sqrtf(vx*vx+vy*vy));
    if(len>.55f){
     int num=min(12,(int)(len*.7f)+2);
     V acc=white(0);
     for(int q=0;q<num;q++){
       float factor=((q+.5f)/num-.5f);
       float xx=min(W-1.01f,max(0.f,x+factor*vx)),yy=min(H-1.01f,max(0.f,y+factor*vy));
       int a=(int)xx,b=(int)yy;float a1=xx-a,b1=yy-b;
       const V* p=frame->col.data()+b*W+a;
       acc+=mix(mix(*p,p[1],a1),mix(p[W],p[W+1],a1),b1);
     }
     res=mix(orig,acc/float(num),.92f);
    }
    float grain=rn[(y+37*idx)&1023][(x+23*idx)&1023]*2.05f;
    if(x>0&&x<W-1&&y>0&&y<H-1){
     V avg=.25f*(frame->col[n-1]+frame->col[n+1]+frame->col[n-W]+frame->col[n+W]);
     res+=.33f*(avg-orig);
    }
    res=res*((1.0f-.064f*(u*u+v*v))*exposure)+white(grain+.53f);
    dst[y*stride+x]=pack(res);
   }
 });
}
void save(const char* fname,B* pixels,int stride){
 auto color=CGColorSpaceCreateDeviceRGB();
 auto ctx=CGBitmapContextCreate(pixels,W,H,8,stride*4,color,(uint32_t)kCGBitmapByteOrder32Little|(uint32_t)kCGImageAlphaPremultipliedFirst);
 auto im=CGBitmapContextCreateImage(ctx);
 auto dest=CGImageDestinationCreateWithURL((__bridge CFURLRef)url(fname),CFSTR("public.jpeg"),1,0);
 CGImageDestinationAddImage(dest,im,(__bridge CFDictionaryRef)@{(__bridge NSString*)kCGImageDestinationLossyCompressionQuality:@.93});
 CGImageDestinationFinalize(dest);CFRelease(dest);CGImageRelease(im);CGContextRelease(ctx);CGColorSpaceRelease(color);
}
int main(int argc,char**argv){@autoreleasepool{
 if(argc>=3&&!strcmp(argv[2],"--preview")){W=360;H=640;f/=3.f;}
 init();Frame buf;
 if(argc<2){vector<B> dst(W*H);for(int idx:{47,125,210,267,302,330,365,390,415,440,467,479}){
 render(buf,idx,dst.data(),W);char name[64];snprintf(name,64,"frame%d.jpg",idx);save(name,dst.data(),W);}return 0;}
 if(!strcmp(argv[1],"--jpeg-pipe")){
  auto color=CGColorSpaceCreateDeviceRGB();
  vector<B> dst(W*H);
  for(int j=0;j<480;j++){@autoreleasepool{
   render(buf,j,dst.data(),W);
   auto ctx=CGBitmapContextCreate(dst.data(),W,H,8,W*4,color,(uint32_t)kCGBitmapByteOrder32Little|(uint32_t)kCGImageAlphaPremultipliedFirst);
   auto im=CGBitmapContextCreateImage(ctx);
   NSMutableData *d=[NSMutableData data];
   auto out=CGImageDestinationCreateWithData((__bridge CFMutableDataRef)d,CFSTR("public.jpeg"),1,0);
   CGImageDestinationAddImage(out,im,(__bridge CFDictionaryRef)@{(__bridge NSString*)kCGImageDestinationLossyCompressionQuality:@.98});
   BOOL ok=CGImageDestinationFinalize(out);
   CFRelease(out);CGImageRelease(im);CGContextRelease(ctx);
   if(!ok||fwrite(d.bytes,1,d.length,stdout)!=d.length)return 7;
   if(j%30==0)fprintf(stderr,"frame %d/480\n",j);
  }}
  CGColorSpaceRelease(color);
  return fflush(stdout)!=0;
 }
 NSError*e=nil;
 AVAssetWriter*writer=[[AVAssetWriter alloc] initWithURL:url(argv[1]) fileType:AVFileTypeMPEG4 error:&e];
 if(!writer){NSLog(@"%@",e);return 1;}
 NSDictionary *opt=@{AVVideoCodecKey:AVVideoCodecTypeH264,AVVideoWidthKey:@(W),AVVideoHeightKey:@(H),AVVideoCompressionPropertiesKey:@{AVVideoAverageBitRateKey:@19500000,AVVideoMaxKeyFrameIntervalKey:@30,AVVideoProfileLevelKey:AVVideoProfileLevelH264HighAutoLevel,AVVideoAllowFrameReorderingKey:@NO},AVVideoColorPropertiesKey:@{AVVideoColorPrimariesKey:AVVideoColorPrimaries_ITU_R_709_2,AVVideoTransferFunctionKey:AVVideoTransferFunction_ITU_R_709_2,AVVideoYCbCrMatrixKey:AVVideoYCbCrMatrix_ITU_R_709_2}};
 auto input=[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:opt];
 auto adapt=[AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:input sourcePixelBufferAttributes:@{(NSString*)kCVPixelBufferPixelFormatTypeKey:@(kCVPixelFormatType_32BGRA),(NSString*)kCVPixelBufferWidthKey:@(W),(NSString*)kCVPixelBufferHeightKey:@(H)}];
 writer.shouldOptimizeForNetworkUse=YES;[writer addInput:input];if(![writer startWriting]){NSLog(@"%@",[writer error]);return 2;}[writer startSessionAtSourceTime:kCMTimeZero];
 for(int j=0;j<480;j++){@autoreleasepool{
  while(![input isReadyForMoreMediaData]){if(writer.status==AVAssetWriterStatusFailed){NSLog(@"%@",[writer error]);return 3;}[NSThread sleepForTimeInterval:.003];}
  CVPixelBufferRef p=nullptr;if(CVPixelBufferPoolCreatePixelBuffer(0,adapt.pixelBufferPool,&p)!=0)return 4;
  CVPixelBufferLockBaseAddress(p,0);render(buf,j,(B*)CVPixelBufferGetBaseAddress(p),(int)CVPixelBufferGetBytesPerRow(p)/4);CVPixelBufferUnlockBaseAddress(p,0);
  BOOL ok=[adapt appendPixelBuffer:p withPresentationTime:CMTimeMake(j,30)];CVPixelBufferRelease(p);if(!ok){NSLog(@"%@",[writer error]);return 5;}
  if(j%30==0)fprintf(stderr,"frame %d/480\n",j);
 }}
 [writer endSessionAtSourceTime:CMTimeMake(480,30)];[input markAsFinished];
 auto sem=dispatch_semaphore_create(0);[writer finishWritingWithCompletionHandler:^{dispatch_semaphore_signal(sem);}];dispatch_semaphore_wait(sem,DISPATCH_TIME_FOREVER);
 if(writer.status!=AVAssetWriterStatusCompleted){NSLog(@"%@",[writer error]);return 6;}
 fprintf(stderr,"Done\n");return 0;
}}
