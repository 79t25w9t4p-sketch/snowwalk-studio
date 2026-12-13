void lakeView(Frame& buf){
 static Frame mirrored;
 mirrored.cam=buf.cam;
 std::fill(mirrored.zbuf.begin(),mirrored.zbuf.end(),9999.f);
 architecture(mirrored,true);
 Builder{mirrored,true}.make();
 Frame *out=&buf;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t row){
   int y=(int)row;Cam cam=out->cam;
   V off=cam.dir+cam.ay*((H*.5f-y-.5f)/f);
   for(int x=0;x<W;x++){
    int j=y*W+x;
    if(out->zbuf[j]<2)continue;
    V d=off+cam.ax*((x+.5f-W*.5f)/f);
    V p=cam.pos+d*out->zbuf[j];
    if(abs(p.y-L)>.01f||p.z>23.2f)continue;
    float a=noise(3.5f*p.x+.68f*cam.t,22*p.z-.61f*cam.t);
    float b=noise(11*p.x-.69f*cam.t,54*p.z+.91f*cam.t);
    float c=noise(5.5f*p.x+cam.t,15*p.z+cam.t);
    float w=sm(19.5,6,p.z);
    int u=(int)roundf(x+(.68f+4*w)*(a+b*.4f));
    int v=(int)roundf(y+(3.1f+27*w)*(a*.74f+.75f*b+.59f*c));
    if(u<0||v<0||u>=W||v>=H)continue;
    int k=v*W+u;
    if(mirrored.zbuf[k]<100){
      out->col[j]=mix(out->col[j],mirrored.col[k]*.84f,.69f-.19f*w)+white(4*(a+b+c));
    }
   }
 });
 Builder{buf,false}.make();
 detailModel(buf);
}
struct Trunk {float x,z,r,sx,sz,phase;};
constexpr Trunk treeline[]={
 {-12.62f,-1.55f,.22f,-.07f,-.21f,4},{-6.10f,-.66f,.14f,.10f,.04f,1},
 {-1.99f,-.64f,.142f,-.026f,.072f,3},{.42f,-.78f,.163f,.028f,.022f,4},
 {3.77f,-.77f,.208f,-.17f,.07f,5},{6.95f,-.67f,.159f,-.04f,.08f,6},{8.8f,-.64f,.208f,.11f,-.07f,7}};
void treeLine(Frame *F,const Trunk &tr,int y,V off){
 auto c=F->cam;V E=c.pos;E.y-=heightAt(V{tr.x,0,tr.z})-.02f;
 // Ray intersections with a gently tapering camphor trunk.
 float ox=E.x-tr.x-tr.sx*E.y,oz=E.z-tr.z-tr.sz*E.y;
 float d0=simd_length(V{ox,0,oz});
 V d=off-c.ax*.5f*(W-1.f)/f;
 V dv=c.ax/f;
 float dx=d.x-tr.sx*d.y,dz=d.z-tr.sz*d.y;
 float tx=dv.x-tr.sx*dv.y,tz=dv.z-tr.sz*dv.y;
 float sig=ox*dz-oz*dx,step=ox*tz-oz*tx;
 int left=0,right=W-1;
 if(abs(step)>1.e-5f){
   float mid=-sig/step,rad=tr.r*1.98f/abs(step);
   left=max(0,int(mid-rad));right=min(W-1,int(mid+rad));
 }
 for(int j=left;j<=right;j++){
   int n=y*W+j;
   V D=d+dv*(float)j;
   float X=dx+j*tx,Z=dz+j*tz,aa=X*X+Z*Z;
   if(aa<.0001f)continue;
   float t=-(ox*X+oz*Z)/aa;
   if(t<=0||t>F->zbuf[n]+.7f)continue;
   float h=E.y+t*D.y;float root=sm(.56f,-.03f,h);
   float bend=.023f*sinf(h*2.4f+tr.phase)+.016f*sinf(h*3.13f);
   float w=tr.r*(1.00f-.037f*h+.41f*root+.038f*sinf(4*h+.73f*tr.phase));
   float newX=ox-bend;
   t=-(newX*X+oz*Z)/aa;
   float dist=(w*w-sq(newX+t*X)-sq(oz+t*Z))/aa;
   if(dist<=0)continue;
   t-=sqrtf(dist);
   h=E.y+t*D.y;if(h<0||h>tr.r*19.2f||t>F->zbuf[n])continue;
   float nx=(newX+t*X)/w,nz=(oz+t*Z)/w;
   float u=atan2f(nz,nx)/(2*kPi)+tr.phase*.7f;
   V wood=bark.tile(u,-h*.534f+tr.phase*.31f);
   float grain=noise(u*88,h*26)*.13f+noise(42*u,h*8)*.06f;
   float luma=dot3(wood,V{.29f,.54f,.17f});
   V dark=V{.53f,.488f,.431f}*luma+white(4);
   float paint=.88f+.054f*sinf(u*9+tr.phase)+.041f*noise(7*u,tr.phase)+.013f*noise(60*u,h*45);
   float a=sm(paint+.014f,paint-.018f,h+grain*.047f);
   V trunk=mix(dark,V{183,185,180}+white(.51f*(luma-103)+grain*36),a*.965f);
   float light=1.f+.23f*nx+.079f*nz+.11f*grain;
   trunk*=light*(1-.34f*root);trunk=mix(trunk,V{51,48,45},sm(tr.r*10.4f,tr.r*18.86f,h));
   F->col[n]=trunk;F->zbuf[n]=t;
 }
}
void walkTrees(Frame&buf){
 Frame *out=&buf;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t row){
   int y=(int)row;Cam c=out->cam;
   V off=c.dir+c.ay*((H*.5f-y-.5f)/f);
   for(int x=0;x<W;x++){
    int n=y*W+x;
    V d=off+c.ax*((x+.5f-W*.5f)/f);
    if(false){
      V P=c.pos+d*out->zbuf[n];
      if(fabsf(P.y)<.003f){
        for(auto &tr:treeline){
         float a=sq(P.x-tr.x)+sq(P.z-tr.z);
         if(a<1.0f)out->col[n]*=1-.44f*sm(sq(tr.r*2.1f),sq(tr.r),a)-.137f*sm(.81f,.01f,a);}
      }
    }
    if(d.y<.125f||d.z<.16f)continue;
    float t=(4.65f-c.pos.z)/d.z;
    if(t>=out->zbuf[n])continue;
    V pt=c.pos+d*t;float X=pt.x,Z=pt.y;
    if(X< -7.0f)continue;
    float leafMargin=1.27f*sq(max(0.f,-3.9f-X))+4.65f+.87f*expf(-.44f*sq(X+.9f))+.18f*noise(2.2*X,3.7f)+.12f*noise(8*X,Z*4)+.079f*noise(28*X,Z*20);
    if(Z<leafMargin-.17f)continue;
    float texX=1050+X*177+2.1f*sinf(1.87f*c.t+X+Z*.81f);
    texX=2150-abs(fr(texX/4300)*4300-2150);
    float texY=906-(Z-3)*210+31*noise(X*1.75f,Z);
    V leaf=canopy.sample(texX,4+fabsf(texY-4));
    float lum=dot3(leaf,V{.24f,.63f,.13f});
    float mask=sm(leafMargin-.09f,leafMargin+.05f,Z+.11f*noise(texX*.065f,texY*.067f)+.21f*noise(texX*.019f,texY*.018f))*sm(213,135,min(leaf.x,leaf.z));
    float fleck=.31f*noise(texX*.057f,texY*.053f)+.22f*noise(texX*.23f,texY*.31f)+lum*.004f;
    V wet=V{29,37,34}+V{.29f,.36f,.295f}*lum;
    wet=mix(wet,leaf*.68f+white(9),sm(.57f,.93f,leaf.z/(1+leaf.y))*sm(110,65,lum));
    wet=mix(wet,frost*.91f,sm(.64f,.89f,fleck));
    out->col[n]=mix(out->col[n],wet,mask);if(mask>.63f)out->zbuf[n]=t;
   }

 });
}
