void lakeRails(Frame& fr){
 Builder b{fr,false};
 V up={0,1,0};
 auto fence=[&](V a,V end,int count){
   V step=(end-a)/float(count);
   V dir=unit(step);
   for(int i=0;i<=count;i++){
     V p=a+step*float(i);
     float s=.86f+.095f*noise(p.x*3,p.z*2);
     V wood=V{118,79,49}*s;
     b.postBox(p,.143f,1.004f,wood);
     b.postBox(p+up*.91f,.148f,.017f,wood*.61f);
     b.postBox(p+up*.989f,.149f,.041f,wood*1.1f);
     b.postBox(p+up*1.03f,.149f,.019f,frost);
     if(i==count)break;
     for(int j=0;j<10;j++){
       V l=p+step*(j*.1f),r=l+step*.1f;
       b.beam(l+up*.802f,r+up*.802f,.091f,.075f,wood*1.08f);
       b.beam(l+up*.874f,r+up*.874f,.092f,.014f,frost*.94f);
       b.beam(l+up*.626f,r+up*.626f,.063f,.068f,wood);
       b.beam(l+up*.113f,r+up*.113f,.07f,.083f,wood*.88f);
       if(j>0)b.postBox(l+up*.18f,.059f,.462f,wood*(.91f+.061f*cosf(43*j+i)));
     }
   }
 };
 fence(V{-13.24,.865,-.09},V{13.64,.865,-.09},14);
 fence(V{-13.24,.071,1.58},V{-13.24,.071,19.14},9);
 fence(V{-13.24,.071,21.45},V{-13.24,.071,36.87},8);
 fence(V{-13.24,.865,-.09},V{-13.24,.071,1.58},1);
 b.beam(V{-13.18f,-.48,-.16},V{13.6,-.48,-.16},.28,1.34,V{109,119,117});
 for(int j=0;j<5;j++){
    float z=j*.312f;
    float y=.871f-(j+1)*.133f;
    b.beam(V{-15.22f,.063f,z+.155f},V{-13.21f,.063f,z+.155f},.313f,y-.063f,V{121,123,120});
    b.beam(V{-15.22f,y,z+.297f},V{-13.21f,y,z+.297f},.04f,.009f,frost*.91f);
 }
 for(float z:{6.21f,26.32f}){
   V p={-15.08f,.065f,z},metal={30,37,39};
   fr.line(p,p+3.59f*up,.047f,metal);fr.line(p,p+up*.53f,.079f,metal);
   fr.line(p+3.53f*up,p+3.76f*up,.027f,metal);
   for(float k:{1.f,-1.f}){
     V side=V{.66f,0,.751f}*k;
     V last=p+up*3.34f;
     for(int j=0;j<=24;j++){
       float a=j*kPi/24;
       V q=p+up*(3.34f+.295f*sinf(a))+side*(.194f*(1-cosf(a)));
       fr.line(last,q,.018f,metal);last=q;
     }
     for(int j=18;j>=0;j--){
       float a=j/18.f;
       V q=last-up*(a*.33f);
       float r=a<.47f?.038f+.20f*a:.123f*sqrtf(max(0.f,1-sq((a-.47f)*1.89f)));
       if(a<.48f)fr.line(q,q-up*.0185f,r,metal);
       else {
         V axis=unit(fr.cam.pos-q);
         V right=unit(cross3(up,axis));
         for(int k=-9;k<=9;k++){
           float h=k/9.f;
           V v=q+r*(h*right+axis*sqrtf(max(0.f,1-h*h))*.99f);
           fr.line(v,v-.025f*up,.014f,V{206,194,160}*(1.19f-.27f*a-.21f*h*h));
         }
       }
     }
   }
 }
 // Grain follows the local axes of the rails, not the frame.
 Frame *out=&fr;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t y){
   Cam c=out->cam; V off=c.dir+c.ay*((H*.5f-y-.5f)/f);
   for(int x=0;x<W;x++){
      int n=int(y)*W+x; V col=out->col[n];
      if(col.x<col.z+25||col.y<col.z+9){
          if(out->zbuf[n]<6){
            V P=c.pos+(off+c.ax*((x+.5f-W*.5f)/f))*out->zbuf[n];
            if(P.z>=0&&P.z<=1.57f&&P.x< -13.21f&&P.x> -15.235f&&P.y<.877f){
              float chip=noise(P.x*39,(P.z+P.y)*57);
              float pat=stone.tile(P.x*.87f,(P.z+P.y)*.87f).y;
              out->col[n]+=white(11*chip+(pat-137)*.42f+11*noise(P.x*7,P.z*6));
            }
          }
          continue;
      }
      V p=c.pos+(off+c.ax*((x+.5f-W*.5f)/f))*out->zbuf[n];
      if(p.y>2.f||(abs(p.x+13.24f)>.094f&&abs(p.z+.09f)>.094f))continue;
      float u=p.x+p.z,v=p.y;
      float g=noise(u*5,v*104)*5+noise(u*121,v*7)*4+noise(u*64,v*68)*4;
      g+=.164f*(bark.tile(u*.73f,v*.61f).y-112);
      out->col[n]=mix(col+white(g),V{143,156,165},.069f);
   }
 });
}
