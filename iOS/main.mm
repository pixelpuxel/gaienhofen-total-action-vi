#import <UIKit/UIKit.h>
#import <MetalKit/MetalKit.h>
#define SEE_METAL 1
#include "../Source/Seefahrt/SeeHud.h"
#if DEBUG
#include "../Source/Seefahrt/SeeFlightTest.h"
#endif
using namespace see;
using Float4=simd_float4;
struct ViewData {Float4 eye,right,up,forward,sunCenter;};
static Float4 vec(V v,float w){return Float4{v.x,v.y,v.z,w};}
static UIColor *inkColor(Color c,CGFloat a=1) {
    V v=rgb(c); return [UIColor colorWithRed:v.x green:v.y blue:v.z alpha:a];
}
static void box(CGRect r, float rad, Color c,float alpha=1) {
    [inkColor(c,alpha) setFill];
    [[UIBezierPath bezierPathWithRoundedRect:r cornerRadius:rad] fill];
}
static void textIn(CGRect r, NSString *s,float size,Color c,bool centered=false,CGFloat weight=UIFontWeightBold) {
    UIFont *font=[UIFont systemFontOfSize:size weight:weight];
    NSMutableParagraphStyle *style=[NSMutableParagraphStyle new];
    style.alignment=centered?NSTextAlignmentCenter:NSTextAlignmentLeft;
    style.lineBreakMode=NSLineBreakByTruncatingTail;
    CGFloat width=[s sizeWithAttributes:@{NSFontAttributeName:font}].width;
    if(width>r.size.width)font=[font fontWithSize:size*r.size.width/(width+1)];
    r.origin.y+=floor((r.size.height-font.lineHeight)/2);
    r.size.height=ceil(font.lineHeight)+2;
    [s drawInRect:r withAttributes:@{NSFontAttributeName:font, NSForegroundColorAttributeName:inkColor(c), NSParagraphStyleAttributeName:style}];
}
static void icon(CGRect r,NSString *name,Color c,float size=19){
    UIImage *im=[[UIImage systemImageNamed:name withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:size weight:UIImageSymbolWeightBold]] imageWithTintColor:inkColor(c)];
    [im drawAtPoint:CGPointMake(CGRectGetMidX(r)-im.size.width/2,CGRectGetMidY(r)-im.size.height/2)];
}
struct Title:Overlay {
    void rect(float x,float y,float w,float h,Color c,float a) override {
        [inkColor(c,a) setFill]; UIRectFillUsingBlendMode(CGRectMake(x,y,w,h),kCGBlendModeNormal);
    }
    void label(float x,float y,float size,Color c,const std::string& str) override {
        NSString *s=str.find("LEERTASTE")==0?@"Tippen zum Starten":@(str.c_str());
        [s drawAtPoint:CGPointMake(x,y) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:size weight:UIFontWeightBold],NSForegroundColorAttributeName:inkColor(c)}];
    }
    void line(float x,float y,float a,float b,float w,Color c)override {
        auto p=[UIBezierPath bezierPath];p.lineWidth=w;p.lineCapStyle=kCGLineCapRound;
        [p moveToPoint:CGPointMake(x,y)];[p addLineToPoint:CGPointMake(a,b)];[inkColor(c) setStroke];[p stroke];
    }
};
static constexpr Color navy=0x071e31,mint=0x49f3ce,amber=0xffc553,paper=0xfffcf4;
static bool premiere(const Scene& g){return g.stage==Scene::total&&g.room==Premiere&&g.showTime<16;}
static NSString *instruction(const Scene& g){
    if(g.stage==Scene::total)return g.room?@"Am Ausgang geht’s zur freien Erkundung.":@"Erkunde den Campus, finde alle acht Taler.";
    switch(g.cue().action){
        case Shoot:return @"Wirf, sobald der Punkt im grünen Feld ist.";
        case Hop:return @"Im markierten Feld auf Springen tippen.";
        case Climb:return @"Turm betreten und Stick nach oben ziehen.";
        case Photograph:return @"Stick nach oben ziehen, oben Foto machen.";
        case Downstairs:return @"Genieß die Aussicht oder geh zurück.";
        case Sprint:return @"Stick bis zum Rand ziehen und sprinten.";
        case Buoy:if(g.stage==52)return @"Stick hoch zum Segeln, seitlich zum Lenken.";break;
        case Moor:return @"Im Zielkreis auf Anlegen tippen.";
        default:break;
    }
    NSString *s=@(g.cue().instruction);
    return [s hasPrefix:@"E   "]?[s substringFromIndex:4]:s;
}
static NSString* actionTitle(const Scene& g){
    if(g.tower)return g.ascent<.999f?@"Aufstieg":g.stage==37?@"Foto":@"Zurück";
    if(g.sailing())return @"Anlegen";
    if(g.stage==Scene::total){
        if(g.mode)return @"Aussteigen";
        if(g.near())return @"Einsteigen";
        if(g.room&&flat(g.local(),{8,0})<1.8f)return @"Film ab";
        if(!g.room&&flat(g.hero,{-83,66})<2.32f)return @"Segeln";
        return @"Öffnen";
    }
    switch(g.cue().action){
        case Shoot:return @"Werfen";case Develop:return @"Fokus";case Show:return @"Film ab";
        case Filter:return @"Wählen";case Door:return @"Öffnen";case SailStart:return @"Ablegen";
        case Climb:return @"Turm";case Pick:return g.stage==0?@"Prüfen":@"Nehmen";
        default:return @"Ziel";
    }
}
static bool active(const Scene& g){
    if(g.tower)return g.ascent>=.999f;
    if(g.sailing())return g.atSlip()&&(g.stage==Scene::total||g.cue().action==Moor);
    if(g.stage==Scene::total)return g.near()||flat(g.hero,g.goal())<1.78f||
        (g.room?flat(g.local(),{8,0})<1.8f:flat(g.hero,{-83,66})<2.32f||flat(g.hero,{74,-107})<1.78f);
    return g.reach()&&g.cue().action!=Walk&&g.cue().action!=Hop&&g.cue().action!=Sprint;
}
struct Controls {
    CGRect move,action,jump,pause,plan,heading,resume,reset,restart;
    float l,r,w,h,top,bottom;
    Controls(UIView *v){
        auto inset=v.safeAreaInsets;
        w=v.bounds.size.width;h=v.bounds.size.height;
        top=inset.top+10;bottom=h-std::max(15.,inset.bottom+3);
        l=std::max(inset.left+5,16.);r=w-std::max(inset.right+5,16.);
        move=CGRectMake(l+9,bottom-116,108,108);
        action=CGRectMake(r-79,bottom-93,76,76);
        jump=CGRectMake(r-152,bottom-65,60,60);
        pause=CGRectMake(r-44,top,44,44);
        plan=CGRectMake(r-96,top,44,44);
        heading=CGRectMake(w/2-36,top,72,48);
        resume=CGRectMake(w/2-174,h/2+74,112,44);
        reset=CGRectOffset(resume,120,0);restart=CGRectOffset(reset,120,0);
    }
};
@interface TouchLayer:UIView {
@public
    Scene *game;
    Keys input;
    bool stopped,confirm,tapped;
    CGPoint delta;
    __weak UITouch *moveFinger,*lookFinger,*jumpFinger;
}
-(void)clearInput;
@end
@implementation TouchLayer
-(void)clearInput{
    moveFinger=lookFinger=jumpFinger=nil;input={};tapped=false;delta=CGPointZero;
}
-(void)moveStick:(CGPoint)p{
    auto r=Controls(self).move;
    float dx=p.x-CGRectGetMidX(r),dy=p.y-CGRectGetMidY(r);
    float len=hypotf(dx,dy),k=35/std::max(35.f,len);
    delta=CGPointMake(dx*k,dy*k);
    float dead=std::max(6.f,.39f*len);
    input.w=dy< -dead;input.s=dy>dead;input.a=dx< -dead;input.d=dx>dead;input.shift=len>=36;
}
-(void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{
    Controls c(self);Scene& g=*game;
    for(UITouch *touch in touches){
        CGPoint p=[touch locationInView:self];
        auto hit=[&](CGRect r){return CGRectContainsPoint(CGRectInset(r,-3,-3),p);};
        if(stopped){
            if(hit(c.resume)){stopped=confirm=false;}
            else if(hit(c.reset)&&!g.tower){input.reset=true;stopped=confirm=false;}
            else if(hit(c.restart)){if(confirm){input.restart=true;stopped=confirm=false;}else confirm=true;}
            continue;
        }
        if(g.opening()||premiere(g)){tapped=true;continue;}
        if(hit(c.pause)){[self clearInput];stopped=true;continue;}
        if(hit(c.plan)){[self clearInput];input.plan=true;continue;}
        if(g.aerial){lookFinger=touch;continue;}
        if(hit(c.heading)||hit(c.action)){
            if(hit(c.action)&&active(g))input.use=true;
            else if(!g.tower){
                V d=g.goal()-g.pos();float a=atan2f(d.y,d.x)-g.cam;
                input.look=atan2f(sinf(a),cosf(a));input.tilt=.18f-g.pitch;
            }
        }else if(hit(c.jump)){jumpFinger=touch;tapped=true;}
        else if(p.x<c.l+180&&p.y>c.bottom-170&&!moveFinger){moveFinger=touch;[self moveStick:p];}
        else if(!lookFinger)lookFinger=touch;
    }
}
-(void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{
    for(UITouch *touch in touches){
        auto p=[touch locationInView:self],q=[touch previousLocationInView:self];
        if(touch==moveFinger)[self moveStick:p];
        if(touch==lookFinger){input.look+=(p.x-q.x)*.009;input.tilt+=(p.y-q.y)*.005;}
    }
}
-(void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{
    for(UITouch *touch in touches){
        if(touch==moveFinger){moveFinger=nil;delta=CGPointZero;input.w=input.s=input.a=input.d=input.shift=false;}
        if(touch==lookFinger)lookFinger=nil;
        if(touch==jumpFinger)jumpFinger=nil;
    }
}
-(void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self touchesEnded:touches withEvent:event];}
-(void)drawRect:(CGRect)dirty{
    Controls c(self); const Scene& g=*game;float w=c.w,h=c.h;
    CGContextRef ctx=UIGraphicsGetCurrentContext();
    CGContextClearRect(ctx,self.bounds);
    if(stopped){
        box(self.bounds,0,navy,.64);box(CGRectMake(w/2-196,h/2-136,392,272),24,navy,.98);
        float x=w/2-174,y=h/2-116;
        textIn({x,y,350,18},@"LICHT AN!     /     PAUSE",12,mint);
        textIn({x,y+21,350,33},@"Sieben Szenen bis zur Premiere",21,paper);
        NSArray *lines=@[@"Links ziehen zum Laufen, bis zum Rand zum Sprinten.",@"Rechts wischen zum Umschauen. Der Pfeil zeigt das Ziel.",@"Tippe auf den Pfeil, um dich zum Ziel zu drehen.",@"Am goldenen Ring leuchtet deine Aktion auf.",@"Beim Segeln nach oben ziehen und seitlich lenken."];
        for(int i=0;i<5;i++)textIn({x,y+61+23*i,350,22},lines[i],13,paper,false,UIFontWeightMedium);
        box(c.resume,14,mint); textIn(c.resume,@"Weiter",14,navy,true);
        if(!g.tower){box(c.reset,14,0x243e54);textIn(c.reset,@"Befreien",14,paper,true);}
        box(c.restart,14,confirm?amber:0x243e54);textIn(c.restart,confirm?@"Wirklich neu?":@"Neustart",14,confirm?navy:paper,true);return;
    }
    if(g.opening()){
        float scale=std::min(w/1280.f,h/720.f);CGContextScaleCTM(ctx,scale,scale);
        Title().intro(g,w/scale,h/scale);return;
    }
    if(premiere(g)&&!g.aerial){
        box({0,0,w,35},0,navy);box({0,h-49,w,49},0,navy);
        textIn({c.l,0,300,35},@"PREMIERE   /   ALBRECHT-DÜRER-SAAL",11,mint);
        textIn({c.r-145,0,145,35},@"Tippen zum Fortfahren",11,paper,true);
        NSArray *names=@[@"01   Der Korbwurf",@"02   Die Farben des Sees",@"03   Das Schloss",@"04   Kreidesprünge",@"05   Über den Dächern",@"06   Die Staffel",@"07   Segeln am See"];
        float t=g.showTime;textIn({c.l,h-49,300,42},names[t<2.57?0:t<4.5?1:t<7?2:t<9?3:t<11?4:t<13?5:6],18,paper);return;
    }
    box(c.pause,15,navy,.87);icon(c.pause,@"pause.fill",paper);
    box(c.plan,15,g.aerial?mint:navy,.9);icon(c.plan,g.aerial?@"xmark":@"map.fill",g.aerial?navy:mint);
    if(g.aerial){
        box({w/2-158,c.bottom-38,316,38},16,navy,.94);
        textIn({w/2-158,c.bottom-38,316,38},@"Campus   ·   Wischen zum Drehen und Zoomen",12,paper,true);return;
    }
    bool done=g.stage==Scene::total;int s=g.stage;
    int reels=(s>=6)+(s>=15)+(s>=22)+(s>=33)+(s>=38)+(s>=49)+(s>=57);
    float mw=std::min(285.f,w/2-c.l-47);
    box({c.l,c.top,mw,73},15,navy,.91);
    textIn({c.l+13,c.top+6,mw-26,15},[NSString stringWithFormat:@"%@    /    %d VON 7 SZENEN",[@(Scene::rooms[g.room]) uppercaseString],reels],10,mint);
    textIn({c.l+13,c.top+21,mw-26,25},done?@"Premiere geschafft!":@(g.cue().title),17,paper,false,UIFontWeightHeavy);
    textIn({c.l+13,c.top+46,mw-26,20},instruction(g),12,paper,false,UIFontWeightMedium);
    V d=g.goal()-g.pos();
    if(!done||g.room){
        box(c.heading,16,navy,.88);
        CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,w/2,c.top+16);
        CGContextRotateCTM(ctx,atan2f(d.y,d.x)-g.cam);icon({-12,-12,24,24},@"location.north.fill",amber,17);CGContextRestoreGState(ctx);
        textIn({w/2-35,c.top+26,70,19},g.tower?[NSString stringWithFormat:@"%d / 150",int(g.ascent*150)]:[NSString stringWithFormat:@"%d m",int(roundf(flat(g.goal(),g.pos())))],12,paper,true);
    }
    box({c.r-182,c.top,78,44},14,navy,.87);
    textIn({c.r-182,c.top+3,78,21},@(Overlay::timer(g.clock).c_str()),13,paper,true);
    textIn({c.r-182,c.top+22,78,18},[NSString stringWithFormat:@"%d / 8 Taler",__builtin_popcount(g.stamps)],10,amber,true);
    box(c.move,54,navy,.43);
    auto ring=[UIBezierPath bezierPathWithOvalInRect:CGRectInset(c.move,5,5)];ring.lineWidth=1.5;
    [inkColor(input.shift?mint:paper,.64) setStroke];[ring stroke];
    box(CGRectOffset(CGRectInset(c.move,33,33),delta.x,delta.y),21,input.shift?mint:paper,.88);
    if(input.shift)textIn({c.l+10,c.bottom-140,106,22},g.mode?@"FAHRT":@"SPRINT",11,paper,true);
    bool ready=active(g);
    box(c.action,38,ready?amber:navy,ready?.98:.78);
    icon({c.action.origin.x,c.action.origin.y+10,76,31},ready?@"hand.tap.fill":@"scope",ready?navy:amber,23);
    textIn({c.action.origin.x+4,c.action.origin.y+39,68,22},ready?actionTitle(g):@"Ziel",13,ready?navy:paper,true);
    if(!g.tower){
        box(c.jump,30,jumpFinger?mint:navy,.84);
        icon({c.jump.origin.x,c.jump.origin.y+7,60,24},g.mode?@"pause.fill":@"arrow.up",jumpFinger?navy:paper,17);
        textIn({c.jump.origin.x+3,c.jump.origin.y+29,54,20},g.mode?@"Bremse":@"Springen",11,jumpFinger?navy:paper,true);
    }
    if(!done&&g.reach()&&(g.cue().action==Shoot||g.cue().action==Develop)){
        box({w/2-115,c.bottom-65,230,60},16,navy,.94);
        textIn({w/2-110,c.bottom-60,220,24},g.notice<0?@"Noch einmal!":g.shot>=0?@"Der Ball fliegt …":@"Tippe im grünen Feld",13,paper,true);
        box({w/2-100,c.bottom-30,200,9},4,0xb75136);box({w/2-37,c.bottom-30,74,9},4,0x03b674);
        box({w/2-107+200*g.meter(),c.bottom-33,14,15},7,paper);
    }else if(s==0||g.tower||g.sailing()){
        float bw=std::min(274.f,2*(c.r-w/2-158));
        box({w/2-bw/2,c.bottom-36,bw,34},15,navy,.83);
        textIn({w/2-bw/2+7,c.bottom-36,bw-14,34},g.tower?@"Stick hoch zum Aufsteigen":g.sailing()?@"Stick hoch zum Segeln":ready?@"Tippe rechts auf Prüfen":@"Links laufen   ·   Rechts umschauen",12,paper,true);
    }
    if(g.flash>0)box(self.bounds,0,paper,g.flash);
}
@end
#if DEBUG
#include "TouchCheck.h"
#endif
// Bundle adjacent triangles. Each room sits below the campus in its own coordinate range.
struct Batch {NSUInteger first,count;V middle;float radius;};
@interface GameView:MTKView<MTKViewDelegate>{
    Scene scene;
    TouchLayer *hud;
    double then;
    int lastTone;
    std::vector<Batch> batches;
    id<MTLCommandQueue> queue;
    id<MTLRenderPipelineState> land,sky,shadow;
    id<MTLDepthStencilState> test,sceneTest;
    id<MTLBuffer> backgrounds;
    id<MTLTexture> shadowTex;
    UIImpactFeedbackGenerator *feedback;
#if DEBUG
    TestRoute route;
    int until;
    bool testing,checked;
#endif
}
-(void)setup;
-(void)interrupt;
@end
@implementation GameView
-(void)layoutSubviews{
    [super layoutSubviews];
    float width=std::min(1512.,self.bounds.size.width*self.contentScaleFactor);
    if(width>0)self.drawableSize=CGSizeMake(width,round(width*self.bounds.size.height/self.bounds.size.width));
}
-(void)interrupt{
    [hud clearInput];hud->stopped=true;self.paused=YES;
}
-(id<MTLRenderPipelineState>)pipeline:(id<MTLLibrary>)lib vertex:(NSString*)v fragment:(NSString*)f{
    MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];
    d.vertexFunction=[lib newFunctionWithName:v];
    if(f){d.fragmentFunction=[lib newFunctionWithName:f]; d.colorAttachments[0].pixelFormat=self.colorPixelFormat;d.rasterSampleCount=self.sampleCount;}
    d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
    NSError* error=nil;auto p=[self.device newRenderPipelineStateWithDescriptor:d error:&error];
    if(!p){NSLog(@"Pipeline %@",error);exit(2);}return p;
}
-(void)setup{
    self.depthStencilPixelFormat=MTLPixelFormatDepth32Float;
    self.colorPixelFormat=MTLPixelFormatBGRA8Unorm;
    self.sampleCount=[self.device supportsTextureSampleCount:2]?2:1;self.preferredFramesPerSecond=30;self.autoResizeDrawable=NO;
    queue=[self.device newCommandQueue];
    scene.init();scene.draw();
    scene.startIntro();
    scene.best=[NSUserDefaults.standardUserDefaults floatForKey:@"Premiere7Best"];
    scene.stamps=(int)[NSUserDefaults.standardUserDefaults integerForKey:@"Stamps"];
    feedback=[[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
    auto lib=[self.device newDefaultLibrary];
    land=[self pipeline:lib vertex:@"campusVert" fragment:@"campusFrag"];
    sky=[self pipeline:lib vertex:@"horizon" fragment:@"skyFrag"];
    shadow=[self pipeline:lib vertex:@"shadowVert" fragment:nil];
    MTLDepthStencilDescriptor* ds=[MTLDepthStencilDescriptor new];
    ds.depthCompareFunction=MTLCompareFunctionLess;ds.depthWriteEnabled=YES;
    test=[self.device newDepthStencilStateWithDescriptor:ds];
    ds.depthCompareFunction=MTLCompareFunctionGreater;sceneTest=[self.device newDepthStencilStateWithDescriptor:ds];self.clearDepth=0;
    auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:1536 height:1536 mipmapped:NO];
    desc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;desc.storageMode=MTLStorageModePrivate;
    shadowTex=[self.device newTextureWithDescriptor:desc];
    backgrounds=[self.device newBufferWithBytes:scene.map.v.data() length:scene.map.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
    const auto& vertices=scene.map.v;
    for(size_t start=0;start<vertices.size();start+=768){
        size_t end=std::min(start+768,vertices.size());
        V lo=vertices[start].p,hi=lo;
        for(size_t j=start+1;j<end;j++){
            V p=vertices[j].p;
            lo={std::min(lo.x,p.x),std::min(lo.y,p.y),std::min(lo.z,p.z)};
            hi={std::max(hi.x,p.x),std::max(hi.y,p.y),std::max(hi.z,p.z)};
        }
        batches.push_back({start,end-start,(lo+hi)*.5f,(hi-lo).len()*.5f+.18f});
    }
    std::vector<Vertex>().swap(scene.map.v);
    hud=[[TouchLayer alloc] initWithFrame:self.bounds];hud->game=&scene;
    hud.multipleTouchEnabled=YES;hud.opaque=NO;hud.backgroundColor=UIColor.clearColor;
    hud.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [self addSubview:hud];self.delegate=self;then=CACurrentMediaTime();
#if DEBUG
    NSString *flag=NSProcessInfo.processInfo.environment[@"SEE_TEST"];
    if(flag){testing=true;until=flag.intValue;}
#endif
}
-(void)mtkView:(MTKView*)v drawableSizeWillChange:(CGSize)size{}
-(void)drawInMTKView:(MTKView*)view{
    @autoreleasepool {
        double now=CACurrentMediaTime();float dt=std::min(.06,now-then);then=now;
        if(!hud->stopped){
#if DEBUG
            if(testing){
                if(!checked&&until==Scene::total){
                    checked=touchCheck(hud);
                    if(!checked)route.steps=24000;
                }
                for(int i=0;i<80&&scene.stage<until&&route.steps<24000;i++)scene.tick(1.f/60,route.next(scene));
                if(scene.stage>=until||route.steps>=24000){
                    testing=false;
                    auto msg=[NSString stringWithFormat:@"stage=%d steps=%d seconds=%.2f touch=%d",scene.stage,route.steps,scene.clock,checked];
                    [msg writeToFile:[NSTemporaryDirectory() stringByAppendingPathComponent:@"route.txt"] atomically:YES encoding:NSUTF8StringEncoding error:nil];
                }
            }else
#endif
            {
                Keys k=hud->input;
                k.space=hud->tapped||hud->jumpFinger!=nil;
                scene.tick(dt,k);
                hud->tapped=false;hud->input={};
                if(hud->moveFinger)[hud moveStick:[hud->moveFinger locationInView:hud]];
            }
            scene.draw();
            if(lastTone!=scene.chime){
                lastTone=scene.chime;
#if DEBUG
                if(!NSProcessInfo.processInfo.environment[@"SEE_TEST"])
#endif
                {
                    [feedback impactOccurred];
                    [NSUserDefaults.standardUserDefaults setFloat:scene.best forKey:@"Premiere7Best"];
                    [NSUserDefaults.standardUserDefaults setInteger:scene.stamps forKey:@"Stamps"];
                }
            }
        }
        [hud setNeedsDisplay];
        if(hud->stopped)return;
        auto pass=self.currentRenderPassDescriptor;if(!pass)return;
        auto frame=[queue commandBuffer];
        [self encodeScene:frame pass:pass aspect:self.drawableSize.width/self.drawableSize.height];
        [frame presentDrawable:self.currentDrawable];[frame commit];
    }
}
-(void)encodeScene:(id<MTLCommandBuffer>)frame pass:(MTLRenderPassDescriptor*)pass aspect:(float)aspect {
        V forward=(scene.aim-scene.eye).unit(),side=see::up.cross(forward).unit(),vertical=forward.cross(side);

        ViewData cam={vec(scene.eye,scene.time),vec(side,2.1f/aspect),vec(vertical,2.1f),vec(forward,0),vec(scene.pos(),0)};
        auto movers=[self.device newBufferWithBytes:scene.actors.v.data() length:scene.actors.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
        auto sp=[MTLRenderPassDescriptor renderPassDescriptor];
        sp.depthAttachment.texture=shadowTex;sp.depthAttachment.loadAction=MTLLoadActionClear;
        sp.depthAttachment.storeAction=MTLStoreActionStore;sp.depthAttachment.clearDepth=1;
        for(int i=0;i<2;i++){
            auto encoder=[frame renderCommandEncoderWithDescriptor:i?pass:sp];
            [encoder setVertexBytes:&cam length:sizeof(cam) atIndex:1];
            if(i){
                [encoder setFragmentBytes:&cam length:sizeof(cam) atIndex:1];
                [encoder setRenderPipelineState:sky];
                [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
                [encoder setFragmentBytes:&cam length:sizeof(cam) atIndex:1];
                [encoder setFragmentTexture:shadowTex atIndex:0];
            }
            [encoder setRenderPipelineState:i?land:shadow];[encoder setDepthStencilState:i?sceneTest:test];
            [encoder setVertexBuffer:backgrounds offset:0 atIndex:0];
            // Test the camera planes or shadow bounds before sending each range to the GPU.
            const float fx=aspect/2.1f,fy=1/2.1f,sx=sqrtf(1+fx*fx),sy=sqrtf(1+fy*fy);
            NSUInteger count=0,start=0;
            bool inside=scene.room&&!scene.aerial&&!scene.opening();
            for(auto& batch:batches){
                V d=batch.middle-scene.eye;
                float z=d.dot(forward),r=batch.radius;
                bool visible=inside?(batch.middle-Scene::center(scene.room)).len()<=r+23:batch.middle.z+r> -24;
                if(i)visible=visible&&z+r>0&&fabsf(d.dot(side))<=fx*z+r*sx&&fabsf(d.dot(vertical))<=fy*z+r*sy;
                else visible=visible&&(batch.middle-scene.pos()).len()<r+130;
                if(visible){if(!count)start=batch.first;count+=batch.count;}
                else if(count){[encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:start vertexCount:count];count=0;}
            }
            if(count)[encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:start vertexCount:count];
            [encoder setVertexBuffer:movers offset:0 atIndex:0];
            [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:scene.actors.v.size()];
            [encoder endEncoding];
        }
}
@end
@interface GameController:UIViewController
@end
@implementation GameController
-(void)loadView{
    GameView *view=[[GameView alloc] initWithFrame:CGRectZero device:MTLCreateSystemDefaultDevice()];
    self.view=view;[view setup];
}
-(BOOL)prefersStatusBarHidden{return YES;}
-(BOOL)prefersHomeIndicatorAutoHidden{return YES;}
-(UIRectEdge)preferredScreenEdgesDeferringSystemGestures{return UIRectEdgeBottom;}
-(UIInterfaceOrientationMask)supportedInterfaceOrientations{return UIInterfaceOrientationMaskLandscape;}
@end
@interface GameWindow:UIResponder<UIWindowSceneDelegate>
@property(strong,nonatomic) UIWindow *window;
@end
@implementation GameWindow
-(void)scene:(UIScene*)scene willConnectToSession:(UISceneSession*)session options:(UISceneConnectionOptions*)options{
    self.window=[[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
    self.window.rootViewController=[GameController new];
    [self.window makeKeyAndVisible];
}
-(void)sceneWillResignActive:(UIScene*)scene{[(GameView*)self.window.rootViewController.view interrupt];}
-(void)sceneDidBecomeActive:(UIScene*)scene{[(GameView*)self.window.rootViewController.view setPaused:NO];}
@end
@interface AppDelegate:UIResponder<UIApplicationDelegate>
@end
@implementation AppDelegate
@end
int main(int argc,char **argv){
    @autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(AppDelegate.class));}
}
