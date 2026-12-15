#import <Cocoa/Cocoa.h>
#import <MetalKit/MetalKit.h>
#define SEE_METAL 1
#include "../Source/Seefahrt/SeeHud.h"

using namespace see;
using Float4=simd_float4;
struct ViewData {Float4 eye,right,up,forward,sunCenter;};
static Float4 vec(V v,float w){return Float4{v.x,v.y,v.z,w};}
static NSColor* paint(Color c,float alpha=1){
    V q=rgb(c);return [NSColor colorWithSRGBRed:q.x green:q.y blue:q.z alpha:alpha];
}
struct MacHud final:Overlay{
    void rect(float x,float y,float w,float h,Color c,float opacity)override{
        [paint(c,opacity) setFill]; NSRectFillUsingOperation(NSMakeRect(x,y,w,h),NSCompositingOperationSourceOver);
    }
    void label(float x,float y,float size,Color c,const std::string& str)override{
        NSFont* f=[NSFont systemFontOfSize:size weight:size>20?NSFontWeightHeavy:NSFontWeightSemibold];
        NSString* s=[NSString stringWithUTF8String:str.c_str()];
        [s drawAtPoint:NSMakePoint(x,y) withAttributes:@{NSFontAttributeName:f,NSForegroundColorAttributeName:paint(c)}];
    }
    void line(float x,float y,float a,float b,float w,Color c)override{
        NSBezierPath* p=[NSBezierPath bezierPath];p.lineWidth=w;p.lineCapStyle=NSLineCapStyleRound;
        [p moveToPoint:NSMakePoint(x,y)];[p lineToPoint:NSMakePoint(a,b)];[paint(c) setStroke];[p stroke];
    }
};
@interface SeeHUDView:NSView
@property(nonatomic,assign) Scene* scene;
@property(nonatomic) BOOL pausedGame;
@end
@implementation SeeHUDView
-(BOOL)isFlipped{return YES;}
-(BOOL)isOpaque{return NO;}
-(NSView*)hitTest:(NSPoint)point{return nil;}
-(void)drawRect:(NSRect)dirty{
    float w=self.bounds.size.width,h=self.bounds.size.height;
    float scale=std::min(w/1280.f,h/720.f);if(scale<=0)return;
    CGContextRef ctx=NSGraphicsContext.currentContext.CGContext;
    CGContextClearRect(ctx,NSRectToCGRect(self.bounds));
    CGContextScaleCTM(ctx,scale,scale);
    MacHud hud;hud.hud(*self.scene,w/scale,h/scale,self.pausedGame);
}
@end
@interface SeeView:MTKView<MTKViewDelegate>{
    Scene scene;
    SeeHUDView* hud;
    Keys keys;
    bool left,right,down,upArrow;
    double then;
    int lastTone;
    id<MTLCommandQueue> queue;
    id<MTLRenderPipelineState> land,sky,shadow;
    id<MTLDepthStencilState> test,sceneTest;
    id<MTLBuffer> backgrounds;
    id<MTLTexture> shadowTex;
    NSSound* tone;
}
@end
@implementation SeeView
-(BOOL)acceptsFirstResponder{return YES;}
-(void)keyDown:(NSEvent*)e{
    if(e.isARepeat)return;
    switch(e.keyCode){
        case 53:[NSApp terminate:nil];break;
        case 34:keys.intro=true;break;case 4:keys.help=true;break;
        case 37:keys.plan=true;break;
        case 3:keys.photo=true;break;
        case 46:keys.mapView=true;break;
        case 35:hud.pausedGame=!hud.pausedGame;break;
        case 13:keys.w=true;break;case 1:keys.s=true;break;
        case 0:keys.a=true;break;case 2:keys.d=true;break;
        case 14:keys.use=true;break;case 49:keys.space=true;break;
        case 8:keys.view=true;break;case 15:keys.reset=true;break;case 45:keys.restart=true;break;
        case 123:left=true;break;case 124:right=true;break;case 125:down=true;break;case 126:upArrow=true;break;
    }
}
-(void)keyUp:(NSEvent*)e{
    switch(e.keyCode){
        case 13:keys.w=false;break;case 1:keys.s=false;break;
        case 0:keys.a=false;break;case 2:keys.d=false;break;case 49:keys.space=false;break;
        case 123:left=false;break;case 124:right=false;break;case 125:down=false;break;case 126:upArrow=false;break;
    }
}
-(void)flagsChanged:(NSEvent*)e{keys.shift=e.modifierFlags&NSEventModifierFlagShift;}
-(void)mouseDragged:(NSEvent*)e{keys.look+=e.deltaX*.008;keys.tilt+=e.deltaY*.006;}
-(void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
-(void)scrollWheel:(NSEvent*)e{keys.look+=e.scrollingDeltaX*.006;keys.tilt+=e.scrollingDeltaY*.004;}
-(void)lost:(NSNotification*)e{
    self.preferredFramesPerSecond=10;keys={};left=right=down=upArrow=false;hud.pausedGame=YES;hud.needsDisplay=YES;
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
    self.sampleCount=[self.device supportsTextureSampleCount:4]?4:1;self.preferredFramesPerSecond=60;
    queue=[self.device newCommandQueue];
    scene.init();scene.draw();
#ifndef SEE_CAPTURE
    scene.startIntro();
#endif
    scene.best=[NSUserDefaults.standardUserDefaults floatForKey:@"Premiere7Best"];
    scene.stamps=(int)[NSUserDefaults.standardUserDefaults integerForKey:@"Stamps"];
    tone=[NSSound soundNamed:@"Pop"];tone.volume=.35;
    NSError* error=nil;
    #ifdef SEE_CAPTURE
    NSURL* url=[NSURL fileURLWithPath:@"Gaienhofen Total Action VI.app/Contents/Resources/See.metallib"];
#else
    NSURL* url=[NSBundle.mainBundle URLForResource:@"See" withExtension:@"metallib"];
#endif
    auto lib=[self.device newLibraryWithURL:url error:&error];if(!lib){NSLog(@"Library %@",error);exit(2);}
    land=[self pipeline:lib vertex:@"campusVert" fragment:@"campusFrag"];
    sky=[self pipeline:lib vertex:@"horizon" fragment:@"skyFrag"];
    shadow=[self pipeline:lib vertex:@"shadowVert" fragment:nil];
    MTLDepthStencilDescriptor* ds=[MTLDepthStencilDescriptor new];
    ds.depthCompareFunction=MTLCompareFunctionLess;ds.depthWriteEnabled=YES;
    test=[self.device newDepthStencilStateWithDescriptor:ds];
    ds.depthCompareFunction=MTLCompareFunctionGreater;sceneTest=[self.device newDepthStencilStateWithDescriptor:ds];self.clearDepth=0;
    auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:4096 height:4096 mipmapped:NO];
    desc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;desc.storageMode=MTLStorageModePrivate;
    shadowTex=[self.device newTextureWithDescriptor:desc];
    backgrounds=[self.device newBufferWithBytes:scene.map.v.data() length:scene.map.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
    hud=[[SeeHUDView alloc] initWithFrame:self.bounds];hud.scene=&scene;
    hud.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;hud.wantsLayer=YES;
    [self addSubview:hud];self.delegate=self;
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(lost:) name:NSWindowDidResignKeyNotification object:self.window];
    then=CACurrentMediaTime();
}
-(void)mtkView:(MTKView*)v drawableSizeWillChange:(CGSize)size{}
-(void)drawInMTKView:(MTKView*)view{
    @autoreleasepool{
        if(self.window.isKeyWindow&&self.preferredFramesPerSecond!=60)self.preferredFramesPerSecond=60;
        double now=CACurrentMediaTime();float dt=std::min(.06,now-then);then=now;
        if(!hud.pausedGame){
            keys.look+=(right-left)*dt*2.15f;keys.tilt+=(down-upArrow)*dt;
            scene.tick(dt,keys);scene.draw();
            if(lastTone!=scene.chime){
                lastTone=scene.chime;[tone stop];[tone play];
                [NSUserDefaults.standardUserDefaults setFloat:scene.best forKey:@"Premiere7Best"];
                [NSUserDefaults.standardUserDefaults setInteger:scene.stamps forKey:@"Stamps"];
            }
        }
        keys.intro=keys.help=keys.plan=keys.photo=keys.mapView=keys.use=keys.reset=keys.restart=keys.view=false;keys.look=keys.tilt=0;
        hud.needsDisplay=YES;
        auto pass=self.currentRenderPassDescriptor;if(!pass)return;
        auto frame=[queue commandBuffer];
        [self encodeScene:frame pass:pass aspect:self.drawableSize.width/self.drawableSize.height];
        [frame presentDrawable:self.currentDrawable];[frame commit];
    }
}
-(void)encodeScene:(id<MTLCommandBuffer>)frame pass:(MTLRenderPassDescriptor*)pass aspect:(float)aspect {
        V forward=(scene.aim-scene.eye).unit(),side=see::up.cross(forward).unit(),vertical=forward.cross(side);

        ViewData cam={vec(scene.eye,scene.time),vec(side,1.19f),vec(vertical,1.19f*aspect),vec(forward,0),vec(scene.pos(),0)};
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
            [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:scene.map.v.size()];
            [encoder setVertexBuffer:movers offset:0 atIndex:0];
            [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:scene.actors.v.size()];
            [encoder endEncoding];
        }
}
@end
#ifndef SEE_CAPTURE
@interface SeeApp:NSObject<NSApplicationDelegate>
@property(strong) NSWindow* window;
@end
@implementation SeeApp
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)app{return YES;}
-(void)applicationDidFinishLaunching:(NSNotification*)note{
    NSRect r=NSMakeRect(0,0,1280,720);
    self.window=[[NSWindow alloc] initWithContentRect:r styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable|NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO];
    self.window.title=@"Gaienhofen Total Action VI";
    self.window.contentMinSize=NSMakeSize(900,510);self.window.releasedWhenClosed=NO;
    SeeView* view=[[SeeView alloc] initWithFrame:r device:MTLCreateSystemDefaultDevice()];
    self.window.contentView=view;[view setup];[self.window center];
    [self.window makeKeyAndOrderFront:nil];[self.window makeFirstResponder:view];[NSApp activateIgnoringOtherApps:YES];
}
@end
int main(int argc,char** argv){
    @autoreleasepool{
        [NSApplication sharedApplication];SeeApp* delegate=[SeeApp new];
        NSApp.delegate=delegate;[NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        [NSApp run]; (void)delegate;
    }return 0;
}

#endif
