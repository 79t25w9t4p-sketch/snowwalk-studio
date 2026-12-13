// Local x follows the facade, y is height above its pavement, +z goes into the entrance.
namespace arch {
enum Finish {SOLID,CERAMIC,MARBLE,GLAZING,METAL,POWDER,CONCRETE,LETTERS,STONE,DARKGLASS,BRASS};
struct Facet{V a,b,c,n,tint; int finish;};
vector<Facet> mesh;
V world(V p){return hall+across*p.x+V{0,p.y+.613f,0}+front*p.z;}
void quad(V a,V b,V c,V d,V color,int m=SOLID){
 V n=unit(cross3(b-a,c-a));
 mesh.push_back({world(a),world(b),world(c),n,color,m});
 mesh.push_back({world(a),world(c),world(d),n,color,m});
}
void box(float x1,float x2,float y1,float y2,float z1,float z2,V c,int m=SOLID){
 V a={x1,y1,z1},b={x2,y1,z1},h={0,y2-y1,0},d={0,0,z2-z1};
 quad(a,a+h,b+h,b,c,m);
 quad(a+d,b+d,b+d+h,a+d+h,c,m);
 quad(a,a+d,a+d+h,a+h,c,m);
 quad(b,b+h,b+d+h,b+d,c,m);
 quad(a+h,a+h+d,b+h+d,b+h,c,m);
 quad(a,b,b+d,a+d,c,m);
}
void rod(V a,V b,float radius,V c,int mt,int segments=12){
 V dir=unit(b-a);V u=unit(cross3(dir,abs(dir.y)>.95f?V{0,0,1}:V{0,1,0}));
 V v=cross3(dir,u);
 V pt=u*radius;
 for(int k=1;k<=segments;k++){
   float th=2*kPi*k/segments;
   V next=radius*(u*cosf(th)+v*sinf(th));
   quad(a+pt,a+next,b+next,b+pt,c,mt);pt=next;
 }
}
void pillar(float x,float z,float lo,float hi,float r,V c,int m){
 rod(V{x,lo,z},V{x,hi,z},r,c,m,28);
 for(float y:{lo,hi-.082f})rod(V{x,y,z},V{x,y+.082f,z},r+.019f,c*.82f,m,28);
}
const V steel={136,145,145}, warm={158,110,94}, tile={143,79,64}, glass={86,132,147},shadow={44,48,48},snow={213,222,229};
void frameWindow(float x1,float x2,float y1,float y2,float z,int panes,V color,bool lower=false){
 float w=(x2-x1)/panes;
 box(x1,x2,y1,y2,z,z+.09f,color,lower?DARKGLASS:GLAZING);
 for(int j=0;j<=panes;j++){
   float x=x1+w*j;
   box(x-.024f,x+.024f,y1,y2,z-.068f,z,steel*.96f,METAL);
 }
 float top=y2-(y2-y1)*.32f;
 for(float y:{y1+.03f,top,y2-.026f})box(x1,x2,y-.026f,y+.026f,z-.055f,z-.002f,steel);
 box(x1,x2,y1-.074f,y1,z-.163f,z+.08f,steel*.74f);
 box(x1,x2,y1,y1+.018f,z-.17f,z-.07f,snow,POWDER);
}
void archWindow(float X,float z,float base){
 float r=1.235f,mid=base+1.22f;
 frameWindow(X-r,X+r,base,mid,z,3,V{57,91,105},true);
 V up={0,.01f,0};
 for(int j=0;j<24;j++){
   float a=j*kPi/24,b=(j+1)*kPi/24;
   V origin={X,mid,z},u={cosf(a),sinf(a),0},v={cosf(b),sinf(b),0};
   V l=origin+u*r,h=origin+v*r;
   quad(origin,l,h,origin,glass,GLAZING);
   V lo={l.x,mid+1.32f,z-.195f},hi={h.x,mid+1.32f,z-.195f};
   V inset={0,0,.195f};
   quad(l-inset,h-inset,hi,lo,V{171,166,154},CONCRETE);
   quad(l,h,h-inset,l-inset,V{115,116,114},CONCRETE);
   rod(l,h,.033f,steel*.86f,METAL,5);
 }
}
void wings(){
 V sand={167,165,152},gray={91,90,84};
 for(int side:{-1,1}){
   float x1=side<0?-21.6f:4.48f,x2=side<0?-4.48f:21.6f;
   box(x1,x2,-.1f,8.21f,2.61f,13.3f,sand,CONCRETE);
   box(x1,x2,7.97f,8.33f,1.87f,2.71f,sand*.89f,CONCRETE);
   box(x1-.06f,x2+.06f,8.33f,8.43f,1.76f,2.69f,snow,POWDER);
   box(x1,x2,.01f,.58f,1.94f,2.62f,gray,STONE);
   box(x1,x2,3.24f,4.15f,1.93f,2.64f,sand*.9f,STONE);
   box(x1,x2,4.09f,4.16f,1.84f,2.12f,snow,POWDER);
   box(x1,x2,3.16f,3.24f,1.886f,2.56f,V{73,69,65});
   box(x1,x2,6.94f,8.12f,2.28f,2.69f,sand,CONCRETE);
   for(int j=0;j<6;j++){
     float x=side*(5.91f+j*2.84f);
     for(float k:{-1.f,1.f})box(x+k*1.325f-.105f,x+k*1.325f+.105f,.51f,7.22f,2.18f,2.69f,sand,CONCRETE);
     frameWindow(x-1.19f,x+1.19f,.59f,3.17f,2.5f,3,V{55,74,72},true);
     if(side==-1)archWindow(x,2.49f,4.41f);
     else frameWindow(x-1.2f,x+1.2f,4.27f,7.19f,2.44f,3,glass);
   }
 }
 box(4.37f,11.7f,0,5.27f,.93f,2.74f,V{98,93,83},MARBLE);
 box(4.32f,11.76f,5.26f,5.32f,.85f,1.44f,snow,POWDER);
 frameWindow(4.47f,7.26f,5.32f,8.01f,1.34f,4,V{78,140,167});
 for(int i=0;i<6;i++)for(int k=0;k<2;k++){
   float x=11.92f+i*1.45f,y=1.1f+4.51f*k;
   box(x,x+.92f,y,y+.57f,1.72f,2.31f,V{154,158,155},CONCRETE);
   rod(V{x+.31f,y+.29f,1.71f},V{x+.31f,y+.29f,1.75f},.23f,shadow,SOLID);
 }
}
// Treads, passage and courtyard all have independent depths.
void entry(){
 V rust={131,77,68},wall={144,145,136},gold={177,144,87};
 for(int j=0;j<10;j++){
   float y=.136f*(j+1),z=-2.77f+j*.302f;
   for(int l=0;l<3;l++){
     float bounds[]={-4.32f,-2.08f,2.08f,4.32f};
     V c=l==1?V{120,78,63}:V{66,76,72};
     box(bounds[l],bounds[l+1],-.024f,y,z,z+.306f,c,STONE);
     box(bounds[l],bounds[l+1],y-.031f,y+.006f,z-.013f,z+.036f,c*1.49f);
   }
   for(float s:{-1.f,1.f}){
     float x=s*4.22f;
     box(x-.106f,x+.106f,y,y+.026f,z,z+.302f,snow,POWDER);
     if(j%3==0)rod(V{x,y,z},V{x,y+.87f,z},.031f,steel,METAL);
   }
 }
 box(-4.43f,4.43f,-.06f,1.36f,.243f,13.2f,V{95,90,84},STONE);
 for(float s:{-1.f,1.f}){
   float x=s*4.22f;
   for(float h:{.46f,.86f})rod(V{x,.134f+h,-2.77f},V{x,1.365f+h,.08f},.036f,steel,METAL);
   float X=s*4.12f;
   box(X-.49f,X+.49f,0,8.04f,.66f,4.82f,rust,MARBLE);
   float k=s*3.87f;
   box(k-.39f,k+.39f,1.45f,4.08f,.56f,.71f,wall*1.2f,STONE);
   box(min(1.65f*s,s*4.1f),max(1.65f*s,s*4.1f),1.36f,4.46f,2.15f,8.86f,shadow,CONCRETE);
   frameWindow(min(1.65f*s,s*3.89f),max(1.65f*s,s*3.89f),1.8f,4.32f,2.11f,2,V{39,52,49},true);
   pillar(s*1.87f,.34f,1.36f,4.34f,.214f,steel,METAL);
   pillar(s*1.87f,.34f,5.32f,6.46f,.214f,gold,BRASS);
   for(float d:{3.12f,6.86f,10.25f})pillar(s*1.51f,d,1.35f,4.21f,.122f,V{86,91,88},METAL);
   box(min(s*1.45f,s*4.12f),max(s*1.45f,s*4.12f),1.35f,1.83f,1.82f,2.15f,V{124,118,107},STONE);
 }
 box(-4.26f,4.26f,4.14f,4.5f,.24f,12.67f,V{74,61,55},STONE);
 box(-1.655f,1.655f,3.63f,4.21f,1.065f,1.41f,V{104,34,30});
 box(-1.554f,1.554f,3.686f,4.15f,1.045f,1.068f,V{26,29,30});
 box(-4.08f,4.08f,4.48f,7.94f,4.33f,9.f,wall,CONCRETE);
 frameWindow(-3.74f,3.74f,5.74f,7.68f,4.198f,8,V{115,161,172});
 box(-3.88f,3.88f,6.42f,7.29f,.15f,1.14f,V{151,91,79},MARBLE);
 box(-3.88f,3.88f,7.29f,7.35f,.12f,1.13f,snow,POWDER);
 box(-4.25f,4.25f,4.325f,5.31f,-.97f,1.73f,tile,CERAMIC);
 box(-4.29f,4.29f,4.26f,4.34f,-.985f,1.74f,V{66,55,48},MARBLE);
 box(-4.28f,4.28f,5.31f,5.376f,-1.f,1.74f,snow,POWDER);
 for(float x:{-3.3f,-1.2f,1.2f,3.3f})rod(V{x,4.235f,-.36f},V{x,4.267f,-.36f},.11f,white(83),SOLID);
 // Back wall seen through the shaded opening
 box(-12,10,0,8,14.2f,14.9f,V{177,180,173},CONCRETE);
 for(int j=-5;j<=4;j++)frameWindow(j*2.08f-.71f,j*2.08f+.71f,1.73f,3.5f,14.1f,2,V{99,123,131});
 box(-8,8,1.28f,1.86f,12.42f,13.63f,V{56,80,57},CONCRETE);
}
void libraryBlock(){
 float cx=dot3(libpos-hall,across),z=dot3(libpos-hall,front);
 V c={154,156,151},dark={98,107,115};
 box(cx-14.38f,cx+14.38f,-.2f,30.96f,z+.62f,z+13.62f,c,CONCRETE);
 box(cx-14.49f,cx+14.49f,30.02f,30.98f,z-.21f,z+13.89f,V{139,142,145},CONCRETE);
 box(cx-14.49f,cx+14.49f,30.98f,31.07f,z-.22f,z+13.99f,snow,POWDER);
 box(cx-14.09f,cx-8.94f,30.96f,32.93f,z+.19f,z+4.72f,V{138,144,151},CONCRETE);
 box(cx-12.72f,cx-10.24f,32.93f,33.78f,z+.74f,z+2.46f,dark,CONCRETE);
 for(int i=0;i<=11;i++){
    float x=cx+(i-5.5f)*2.57f;
    box(x-.18f,x+.18f,0,30.4f,z-.12f,z+.72f,c,CONCRETE);
    if(i==11)break;
    for(int j=1;j<10;j++){
      float y=j*3.018f;
      float random=rn[510+i][j];
      box(x+.18f,x+2.39f,y-.54f,y+.45f,z+.078f,z+.68f,c*.96f,CONCRETE);
      box(x+.18f,x+2.39f,y+.37f,y+.46f,z-.034f,z+.63f,V{131,134,136});
      frameWindow(x+.18f,x+2.39f,y+.49f,y+2.43f,z+.505f,3,V{96,118,136}+white(random*14));
      if(random>.67f){
        box(x+.38f,x+1.17f,y+.51f,y+.99f,z-.09f,z+.34f,V{172,170,163},CONCRETE);
        box(x+.43f,x+.92f,y+.58f,y+.94f,z-.13f,z-.09f,dark);
      }
    }
 }
 // Window returns along west flank
 for(int j=1;j<10;j++)for(int i=0;i<4;i++){
   float y=j*3.018f,az=z+1.4f+i*3.04f;
   box(cx-14.47f,cx-14.39f,y+.52f,y+2.38f,az,az+1.63f,V{83,104,116},GLAZING);
   box(cx-14.56f,cx-14.38f,y+.39f,y+.53f,az-.066f,az+1.7f,steel);
 }
}
// Extrude rows of the actual glyph shapes. Only the letters come from font data.
void letters(NSString *words,float middle,float cy,float baseZ,float advance,float size,V gold){
 const int n=64;
 vector<unsigned char> pixels(n*n);
 auto cs=CGColorSpaceCreateDeviceGray();
 auto ctx=CGBitmapContextCreate(pixels.data(),n,n,8,n,cs,kCGImageAlphaNone);
 auto font=CTFontCreateWithName(CFSTR("STKaiti"),57,NULL);
 for(int i=0;i<(int)words.length;i++){
    CGContextSetGrayFillColor(ctx,0,1);CGContextFillRect(ctx,CGRectMake(0,0,n,n));
    CGContextSetGrayFillColor(ctx,1,1);
    NSAttributedString *one=[[NSAttributedString alloc] initWithString:[words substringWithRange:NSMakeRange(i,1)] attributes:@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)font,(__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES}];
    auto line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)one);
    CGContextSetTextPosition(ctx,3,13);CTLineDraw(line,ctx);CFRelease(line);
    float x=middle+(i-(words.length-1)*.5f)*advance;
    for(int j=0;j<n;j++){
      int k=0;
      while(k<n){
        if(pixels[n*j+k]<86){k++;continue;}
        int start=k;while(k<n&&pixels[n*j+k]>=86)k++;
        float l=x+(start-32.5f)*size/n,r=x+(k-31.5f)*size/n,y=cy+(31.f-j)*size/n;
        box(l+.027f,r+.029f,y-.044f,y-.017f,baseZ-.009f,baseZ+.004f,gold*.18f);
        box(l,r,y-.004f,y+size/n+.004f,baseZ-.074f,baseZ-.012f,gold,LETTERS);
      }
    }
 }
 CFRelease(font);CGContextRelease(ctx);CGColorSpaceRelease(cs);
}
void build(){
 entry();wings();libraryBlock();
 letters(@"教学楼",0,4.835f,-.97f,1.69f,.83f,V{255,213,124});
 fprintf(stderr,"architecture: %lu triangles\n",mesh.size());
}
V shade(const Facet &F,V p,V de){
 float x=p.x,y=p.y,z=p.z;
 V n=F.n,c=F.tint;
 float u=abs(n.x)>.6f?z:x,v=abs(n.y)>.6f?z:y;
 float variation=noise(u*2.7f,v*3.4f)*4+noise(u*22,v*26)*4;
 float bright=.87f+.13f*abs(n.z)-.12f*abs(n.x)+.29f*n.y;
 if(F.finish==LETTERS)return c*(n.z<-.6f?1.f+.11f*noise(x*6,y*27):.46f);
 if(F.finish==GLAZING||F.finish==DARKGLASS){
   V ray=de-2*dot3(de,n)*n;
   float a=ray.x*17+x*.5f,b=ray.y*23+y*.67f;
   float l=noise(2*a,2*b)*11+noise(a*4,b*4)*6+noise(a,b)*10;
   c+=white(l+19*ray.y);
   if(F.finish==DARKGLASS)c*=.87f;
   if(y>6&&z<15)c+=V{8,12,10};
 }else if(F.finish==METAL||F.finish==BRASS){
   float h=abs(dot3(n,de));
   float band=sq(sq(cosf(h*8+2*n.x)));
   c=c*(.4f+.52f*h+.43f*band)+white(48*sq(band)+8*noise(x*15,z*24));
 }else if(F.finish==POWDER){
   return c+white(3*variation*.34f);
 }else if(F.finish==MARBLE||F.finish==CERAMIC||F.finish==STONE){
   float s=F.finish==CERAMIC?.071f:F.finish==MARBLE?.77f:.365f;
   float h=F.finish==CERAMIC?.17f:F.finish==MARBLE?.71f:.44f;
   float edge=sm(.015f,.0f,s*abs(fr(u/s)-.5f))+sm(.013f,0,h*abs(fr(v/h)-.5f));
   c+=white(variation+5*noise(floorf(u/s+.5f),floorf(v/h+.5f))-edge*18);
 }else if(F.finish==CONCRETE)c+=white(variation+noise(u*9,v*.43f)*6);
 if(z<15){
   if(y<4.29f&&y>1.31f&&abs(x)<4.31f&&z>-.88f){
     bright*=1-.42f*sm(.06f,2.5f,z)*sm(1.4f,4.26f,y);
     if(z>2.1f&&z<11.6f)bright*=.79f;
   }
   if(abs(x)>4.31f)bright*=.92f+.07f*noise(x*.64f,y*.79f);
   if(z>1.9f)bright-=.14f*sm(4.97f,4.09f,y)*sm(3.01f,3.24f,y);
   bright*=.73f+.27f*sm(.01f,1.43f,y);
 }else{
   bright*=.96f-.18f*sm(27.77f,8.5f,y);
   if(F.finish==GLAZING)bright*=.8f+.2f*sm(.51f,1.22f,fr(y/3.018f)*3.018f);
   c=mix(c,V{121,139,160},.21f);
 }
 return mix(c*bright,V{182,195,205},z>17?.267f:.092f);
}
struct Sample{float iz; int id;};
void draw(Frame& frame,bool mirror){
 Cam cam=frame.cam;
 if(cam.dir.x>-.055f)return;
 int ss=mirror?1:2;
 int width=W*ss,height=H*ss;
 static vector<Sample> samples;
 samples.resize(width*height);
 int X0=width,Y0=height,X1=0,Y1=0;
 auto project=[&](V p){
    if(mirror)p.y=2*L-p.y;
    V v=frame.project(p);v.x*=ss;v.y*=ss;return v;
 };
 for(int k=0;k<(int)mesh.size();k++){
   const auto &T=mesh[k];
   if(mirror && T.finish==LETTERS)continue;
   V a=project(T.a),b=project(T.b),c=project(T.c);
   if(min({a.z,b.z,c.z})<1.f)continue;
   int x0=max(0,int(min({a.x,b.x,c.x}))),x1=min(width-1,int(max({a.x,b.x,c.x})));
   int y0=max(0,int(min({a.y,b.y,c.y}))),y1=min(height-1,int(max({a.y,b.y,c.y})));
   if(x1<x0||y1<y0)continue;
   V u=b-a,v=c-a;
   float det=u.x*v.y-u.y*v.x;
   if(abs(det)<.00001f)continue;
   X0=min(X0,x0);X1=max(X1,x1);Y0=min(Y0,y0);Y1=max(Y1,y1);
   float A=1.f/a.z,B=1.f/b.z-A,C=1.f/c.z-A;
   float sx=v.y/det,sy=-v.x/det,tx=-u.y/det,ty=u.x/det;
   for(int y=y0;y<=y1;y++){
     float dy=y+.5f-a.y,dx=x0+.5f-a.x;
     float s=dx*sx+dy*sy,t=dx*tx+dy*ty;
     Sample *row=samples.data()+width*y;
     for(int x=x0;x<=x1;x++,s+=sx,t+=tx){
       if(s<-.00003f||t<-.00003f||s+t>1.00003f)continue;
       float iz=A+B*s+C*t;
       if(iz>row[x].iz)row[x]={iz,k};
     }
   }
 }
 if(Y0>Y1||X0>X1)return;
 V eye=cam.pos;if(mirror)eye.y=2*L-eye.y;
 Frame* F=&frame;
 int y0=Y0/ss,x0=X0/ss,x1=X1/ss;
 dispatch_apply(Y1/ss-y0+1,dispatch_get_global_queue(0,0),^(size_t i){
   int y=i+y0;V off=cam.dir+cam.ay*((.5f*H-y-.5f)/f);
   for(int x=x0;x<=x1;x++){
     int n=y*W+x;
     V d=off+cam.ax*((x+.5f-.5f*W)/f);
     if(mirror)d.y*=-1;
     V der={dot3(d,across),d.y,dot3(d,front)};
     V acc=white(0);float best=F->zbuf[n];
     int seen=0;
     for(int oy=0;oy<ss;oy++)for(int ox=0;ox<ss;ox++){
       auto &s=samples[(y*ss+oy)*width+x*ss+ox];if(s.iz==0)continue;
       float z=1/s.iz;int id=s.id;s.iz=0;
       if(z>=F->zbuf[n])continue;
       V p=eye+z*(d+cam.ax*((ox-.5f)/float(ss)/f)+cam.ay*((.5f-oy)/float(ss)/f))-hall;
       V local={dot3(p,across),p.y-.613f,dot3(p,front)};
       acc+=shade(mesh[id],local,der);
       best=min(best,z);seen++;
     }
     if(seen){
       if(mirror){F->col[n]=acc;F->zbuf[n]=best;}
       else{F->col[n]=(acc+F->col[n]*float(4-seen))*.25f;if(seen>=2)F->zbuf[n]=best;}
     }
   }
 });
}
}
void buildCampus(){arch::build();}
void architecture(Frame& f,bool mirror){arch::draw(f,mirror);}
