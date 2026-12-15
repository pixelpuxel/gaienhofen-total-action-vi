// Reproducible gameplay screenshots. Uses the same Metal pipelines and HUD as the app.
#define SEE_CAPTURE
#include "main.mm"
#include "../Source/Seefahrt/SeeFlightTest.h"

@implementation SeeView (Snapshots)
-(void)saveShot:(NSString*)name{
    @autoreleasepool {
        const int W=1920,H=1080;
        scene.camera();scene.draw();
        auto make=[&](MTLPixelFormat fmt,int samples){
            auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:W height:H mipmapped:NO];
            desc.usage=MTLTextureUsageRenderTarget;
            desc.storageMode=samples>1||fmt==MTLPixelFormatDepth32Float?MTLStorageModePrivate:MTLStorageModeShared;
            desc.textureType=samples==1?MTLTextureType2D:MTLTextureType2DMultisample;
            desc.sampleCount=samples;
            return [self.device newTextureWithDescriptor:desc];
        };
        auto pass=[MTLRenderPassDescriptor renderPassDescriptor];
        auto out=make(self.colorPixelFormat,1);
        auto color=pass.colorAttachments[0];
        color.texture=self.sampleCount>1?make(self.colorPixelFormat,(int)self.sampleCount):out;
        color.storeAction=self.sampleCount>1?MTLStoreActionMultisampleResolve:MTLStoreActionStore;
        if(self.sampleCount>1)color.resolveTexture=out;
        pass.depthAttachment.texture=make(MTLPixelFormatDepth32Float,(int)self.sampleCount);
        pass.depthAttachment.clearDepth=0;pass.depthAttachment.loadAction=MTLLoadActionClear;
        auto frame=[queue commandBuffer];
        [self encodeScene:frame pass:pass aspect:float(W)/H];
        [frame commit];[frame waitUntilCompleted];
        if(frame.error){NSLog(@"%@",frame.error);exit(1);}
        std::vector<uint32_t> data(W*H);
        [out getBytes:data.data() bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
        auto cs=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto ctx=CGBitmapContextCreate(data.data(),W,H,8,4*W,cs,uint32_t(kCGImageAlphaPremultipliedFirst)|uint32_t(kCGBitmapByteOrder32Little));
        [NSGraphicsContext saveGraphicsState];
        NSGraphicsContext.currentContext=[NSGraphicsContext graphicsContextWithCGContext:ctx flipped:YES];
        CGContextTranslateCTM(ctx,0,H);CGContextScaleCTM(ctx,1.5,-1.5);
        MacHud ui;ui.hud(scene,1280,720,false);
        [NSGraphicsContext restoreGraphicsState];
        if(!name){
            CGContextFlush(ctx);
            if(fwrite(data.data(),4,W*H,stdout)!=size_t(W*H))exit(3);
            CGContextRelease(ctx);CGColorSpaceRelease(cs);return;
        }
        auto cg=CGBitmapContextCreateImage(ctx);
        NSBitmapImageRep* bitmap=[[NSBitmapImageRep alloc] initWithCGImage:cg];
        NSData* png=[bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        if(![png writeToFile:[NSString stringWithFormat:@"Ansichten/%@.png",name] atomically:YES])exit(2);
        CGImageRelease(cg);CGContextRelease(ctx);CGColorSpaceRelease(cs);
    }
}
-(void)introFilm{
    scene.stamps=0;scene.startIntro();
    for(int i=0;i<198;i++){
        [self saveShot:nil];
        scene.tick(1.f/30.f,{});
    }
}
-(void)highlights{
    scene.stamps=0;scene.reset();scene.startIntro();
    for(int i=0;i<174;i++){
        [self saveShot:nil];
        scene.tick(1.f/30.f,{});
    }
    scene.introTime=6;
    TestRoute route;
    for(int i=0;i<15000&&scene.stage<Scene::total;i++){
        scene.tick(1.f/60,route.next(scene));
        if(i%2==0&&(i<243||(scene.stage==2&&scene.clock<8.5f)||(scene.stage==3&&scene.clock<12)||
                   (scene.stage==10&&!scene.mode&&flat(scene.hero,scene.boat.p)<12)||
                   (scene.stage==11&&flat(scene.boat.p,scene.route[10])<22)||
                   (scene.stage==15&&flat(scene.pos(),scene.goal())<32))){
            float original=scene.cam;
            if(scene.stage==2)scene.cam-=.94f*clamp((8.5f-scene.clock)*.32f,0,1);
            [self saveShot:nil];
            scene.cam=original;
        }
    }
    if(scene.stage!=Scene::total)exit(4);
    for(int i=0;i<60;i++){
        [self saveShot:nil];
        Keys k;k.space=true;k.look=-.019f;scene.tick(1.f/30.f,k);
    }
}
-(void)series{
    auto& g=scene;
    g.stamps=0;g.time=1.5f;
    for(float t:{1.23f,4.18f}){
        g.introTime=t;[self saveShot:t<2?@"Initialen":@"Titel"];
    }
    g.introTime=6;
    g.aerial=true;g.photo=1;g.airYaw=0;[self saveShot:@"Brueckenblick"];
    g.photo=3;[self saveShot:@"Spielfeld"];
    g.photo=4;[self saveShot:@"Herbst"];
    g.aerial=false;g.photo=0;
    [self saveShot:@"Spielstart"];
    g.hero={12,-6,5.49f};g.cam=g.heading=.11f;g.pitch=-.024f;
    [self saveShot:@"Auf-der-Bruecke"];
    g.stage=1;g.clock=2.2f;g.hero={47,14,5.49f};g.cam=g.heading=1.46f;g.pitch=.4f;
    [self saveShot:@"Zum-Wagen"];
    g.stage=2;g.clock=9.6f;g.mode=1;g.car={{60,34,.09f},0,12.4f};g.cam=.07f;g.pitch=.19f;
    [self saveShot:@"Uferfahrt"];
    g.cam=-.87f;g.pitch=.121f;g.zoom=.829f;[self saveShot:@"Sportwagen"];
    g.cam=2.41f;[self saveShot:@"Front"];g.zoom=1;
    g.mode=0;g.stage=10;g.car.p={80,35,.09f};g.clock=71.4f;g.hero={81,62,.09f};g.cam=g.heading=2.06f;g.pitch=.32f;
    [self saveShot:@"Am-Steg"];
    g.mode=2;g.stage=15;g.clock=102.5f;g.boat={{-2,72,-.42f},.07f,16.3f};g.cam=-.27f;g.pitch=.21f;
    [self saveShot:@"Regatta"];
    g.stage=14;g.clock=94.4f;g.boat={{-82,83,-.42f},-.246f,18.3f};g.cam=-.47f;g.pitch=.19f;
    [self saveShot:@"Vom-See"];
}
@end
int main(int argc,char** argv){
    @autoreleasepool{
        [NSApplication sharedApplication];
        SeeView* view=[[SeeView alloc] initWithFrame:NSMakeRect(0,0,1280,720) device:MTLCreateSystemDefaultDevice()];
        view.paused=YES;[view setup];if(argc>1&&std::string(argv[1])=="--intro")[view introFilm];else if(argc>1&&std::string(argv[1])=="--highlights")[view highlights];else [view series];
    }
}
