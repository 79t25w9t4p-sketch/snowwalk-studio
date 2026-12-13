#import <CoreText/CoreText.h>
// Glyphs are anchored in the surveyed UV coordinates of the distant rock.
Map ink;
void initInscription(){
 ink.w=512;ink.h=512;ink.a.resize(512*512);
 auto s=CGColorSpaceCreateDeviceRGB();auto ctx=CGBitmapContextCreate(ink.a.data(),512,512,8,2048,s,(uint32_t)kCGBitmapByteOrder32Little|(uint32_t)kCGImageAlphaPremultipliedFirst);
 CGContextSetRGBFillColor(ctx,0,0,0,1);CGContextFillRect(ctx,CGRectMake(0,0,512,512));
 auto font=CTFontCreateWithName(CFSTR("STKaiti"),84,NULL);
 CGContextSetRGBFillColor(ctx,1,1,1,1);
 NSString *words=@"厚德载物上善若水";
 for(int i=0;i<8;i++){
  NSAttributedString *one=[[NSAttributedString alloc] initWithString:[words substringWithRange:NSMakeRange(i,1)] attributes:@{(__bridge NSString *)kCTFontAttributeName:(__bridge id)font,(__bridge NSString *)kCTForegroundColorFromContextAttributeName:@YES}];
  auto line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)one);
  CGContextSetTextPosition(ctx,(i<4?117:284)+1.8*cos(i*4),512-((i<4?114:211)+(i%4)*91));
  CTLineDraw(line,ctx);CFRelease(line);
 }
 CFRelease(font);CGColorSpaceRelease(s);CGContextRelease(ctx);
}
V rockLetters(float x,float y,V original){
 if(x<526||x>612||y<1060||y>1146)return original;
 float u=(x-526)*6,v=(y-1060)*6;
 float m=ink.sample(u,v).x/255.f;
 float edgeLight=ink.sample(u-1.7f,v-2.4f).x/255.f;
 float weight=0;
 for(float a:{-1.9f,1.9f})for(float b:{-1.9f,1.9f})weight+=ink.sample(u+a,v+b).x/1020;
 float cover=sm(525,542,x)*sm(612,590,x)*sm(1061,1072,y)*sm(1146,1135,y);
 V base=original;
 if(cover>.03f){
  V mean=white(0);
  for(float a:{-3.f,0.f,3.f})for(float b:{-2.f,0.f,2.f})mean+=school.sample(x+a,y+b)/9.f;
  base=mix(original,mean,.48f*cover);
 }
 return base+white(9.f*edgeLight-45.f*(.41f*m+.59f*weight));
}
