void detailModel(Frame&buf){
 Frame *p=&buf;
 dispatch_apply(H,dispatch_get_global_queue(0,0),^(size_t y){
   Cam cam=p->cam;
   V a=cam.dir+cam.ay*((H*.5f-y-.5f)/f);
   for(int x=0;x<W;x++){
     int k=y*W+x;float z=p->zbuf[k];
     if(z<9||z>35)continue;
     V v=cam.pos+z*(a+cam.ax*((x+.5f-W*.5f)/f));
     if(v.z<15.21f||v.z>23.01f||v.y<lake+.003f||v.y>4.82f)continue;
     V C=p->col[k];
     float u=v.x+.73f*v.z;
     float fine=grit.tile(u*1.09f,v.y*1.09f).y-105;
     float low=noise(u*2.8f,v.y*3.58f),high=noise(u*13.f,18*v.y);
     float shade=1.f-.18f*sm(.19f,-.43f,v.y);
     if(v.y<.76f)shade-=.114f*sm(.78f,.6f,v.y)*sm(3.1f,1.4f,abs(v.x));
     float t=(C.x-C.y>26.f)?.14f:.24f;
     C=shade*C+white(t*fine+low*5+high*4);
     p->col[k]=mix(C,V{174,192,196},.092f);
   }
 });
}
