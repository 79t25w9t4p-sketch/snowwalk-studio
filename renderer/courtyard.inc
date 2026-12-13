#include "rail.inc"
struct Crown{V p;float rx,ry,seed;};
vector<Crown> crowns;
vector<Trunk> stems;
void grow(Frame& frame,V base,float h,float radius,int id){
 auto rand1=[&](int k){return rn[id+40][k+18];};
 float lean=.63f*rand1(6);stems.push_back(Trunk{base.x,base.z,.021f*h,.18f*rand1(3)/h,lean/h,float(id)});
 auto at=[&](float t){return base+V{.18f*t*rand1(3),h*t,lean*t+.024f*sinf(9*t)};};
 V wood=V{48,46,44}* (1.02f+.18f*rand1(11));
 auto limb=[&](V a,V b,float rad,V colour){
   frame.line(a,b,rad,colour);
   frame.line(a+front*(-.67f*rad)+across*(.43f*rad),b+front*(-.67f*rad)+across*(.43f*rad),rad*.32f,colour*1.3f);
 };
 for(int j=4;j<10;j++){
   V a=at(.065f*j),b=at(.065f*(j+1));
   limb(a,b,.018f*h*(1.1f-.053f*j),wood);}
 for(int i=0;i<10;i++){
   float sig=(i%2?-1.f:1.f);
   float r=rand1(16+i),side=sig*(.32f+.48f*(1-i*.094f)+r*.21f);
   float top=.66f+.034f*i+.11f*rand1(40+i);
   V a=at(.245f+.027f*i+.051f*r),b=at(top)+across*(radius*side)+front*(radius*.52f*rand1(60+i));
   V q=mix(a,b,.57f)-across*(sig*radius*(.11f+.09f*rand1(81+i)));
   limb(a,q,h*.0098f,wood*.86f);limb(q,b,h*.0067f,wood);
   for(int k=0;k<4;k++){
     V target=b+across*(rand1(103+4*i+k)*radius*.33f)+V{0,h*.15f*rand1(147+i*4+k),0};
     limb(mix(q,b,.25f*k),target,h*.0034f,wood);
   }
   crowns.push_back({b,radius*(.51f+.128f*rand1(i+195)),h*(.196f+.045f*rand1(235+i)),rand1(261+i)*80});}
}
void courtyard(Frame &fr0){
 crowns.clear();stems.clear();
 int id=1;
 auto tree=[&](V location,float h,float r){location.y=heightAt(location)-.018f;grow(fr0,location,h,r,id++);};

 for(float z:{-.87f,12.72f,16.0f,22.6f,28.5f,34.51f}){
   V p={-16.55f+.18f*rn[id][63],0,z};
   tree(p,8.55f+1.07f*rn[id][32],(z<0?2.1f:2.93f)+.34f*rn[id][21]);}
 for(float z:{-.86f,1.72f,18.38f,21.36f,26.6f,31.72f,36.7f}){
   V p={-20.83f+.29f*rn[id][78],0,z};
   if(dot3(hall-p,front)<10.15f)p.x+=2.16f;
   tree(p,9.41f+1.73f*rn[id][132],(z<3?2.26f:2.83f)+.25f*rn[id][127]);}
 for(int j=0;j<6;j++)tree(V{-15.f,0,24.3f+j*2.6f},12.1f+rn[j][720]*2.f,4.25f);
 for(int j=0;j<45;j++){
   float u=j*.9f-19.7f;
   if(abs(u)<5.6f)continue;
   V p=hall+across*u-3.37f*front;
   p.y=.83f;
   crowns.push_back({p,.94f,.52f+rn[j][70]*.15f,rn[j][116]*33});
 }
 for(float u:{-14.78f,-10.48f,-6.55f,7.42f,11.33f,16.7f}){
   V p=hall+u*across-3.06f*front;
   float h=2.16f+.35f*cosf(5.72f*u);
   fr0.line(p+V{0,.58f,0},p+V{0,h+.8f,0},.08f,V{48,46,43});
   for(int i=0;i<7;i++){
      float theta=i*2*3.14159265f/7;
      crowns.push_back({p+V{.63f*cosf(theta),h+.44f+.43f*sinf(3*theta),.82f*sinf(theta)},1.04f,h*.73f,28*u+13*i});}
 }
 Builder curb{fr0,false};
 for(float u=-24;u<24;u+=1.f){
   V p=hall+across*u-front*11.64f+V{0,.604f,0};
   V a=p+across*.986f;
   curb.beam(p,a,.18f,.139f,V{126,122,113});
   curb.beam(p+V{0,.14f,0},a+V{0,.14f,0},.18f,.014f,frost*.87f);
   V q=hall+across*u-front*3.57f+V{0,.606f,0};
   curb.beam(q,q+across*.988f,.13f,.137f,V{150,152,146});
 }
 Frame* F=&fr0;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t row){
   Cam c=F->cam;
   V off=c.dir+c.ay*((H*.5f-row-.5f)/f)-c.ax*((W*.5f-.5f)/f);
   V step=c.ax/f;
   for(auto &tr:stems)treeLine(F,tr,row,off+c.ax*((W*.5f-.5f)/f));
   for(auto &tr:crowns){
     V delta=tr.p-c.pos;
     float k=dot3(delta,c.dir);
     if(k<.51f)continue;
     V cp=F->project(tr.p);
     if(fabsf(cp.y-row)>3.51f*f*tr.ry/k)continue;
     int left=max(0,(int)(cp.x-2*f*tr.rx/k)),right=min(W-1,(int)(cp.x+2*f*tr.rx/k));
     if(right<left)continue;
     V normal=unit(V{delta.x,0,delta.z}),side=V{normal.z,0,-normal.x};
     float depth=dot3(normal,delta);
     for(int x=left;x<=right;x++){
       V d=off+step*float(x);int n=row*W+x;
       float t=depth/dot3(normal,d);
       if(t>=F->zbuf[n]||t<1)continue;
       V pt=d*t-delta;
       float X=dot3(pt,side),Y=pt.y;
       float r=sq(X/tr.rx)+sq(Y/tr.ry);
       if(r>1.64f)continue;
       float a=X+tr.seed,b=Y-tr.seed;
       float fuzz=noise(a*3.9f,b*3.6f)*.23f+noise(a*10,b*13)*.17f+noise(a*33,b*39)*.25f;
       float alpha=sm(1.03f,.989f,r+fuzz);
       if(alpha<.01f)continue;
       float u=984+X*38+tr.seed*.31f,v=971-Y*42+tr.seed*.85f;
       V leaves=school.sample(max(820.f,min(1155.f,u)),min(1220.f,max(774.f,v)));
       float l=.31f*leaves.x+.58f*leaves.y+.11f*leaves.z;
       float light=.775f+.235f*Y/tr.ry+.097f*noise(a*2,b*2);
       V color=V{13,17,20}+light*(leaves*.49f+white(l*.27f+fuzz*26));
       float ice=noise(6*a,8*b)*.18f+.23f*noise(33*a,b*41)+.227f*noise(a*67,b*63)+.27f*Y/tr.ry+.004f*(l-70);
       color=mix(color,frost*(.78f+light*.084f),sm(.34f,.69f,ice));
       color=mix(color,V{179,195,205},sm(6,56,t)*.29f);
       F->col[n]=mix(F->col[n],color,alpha);
       if(alpha>.51f)F->zbuf[n]=t;
     }
   }
 });
}
