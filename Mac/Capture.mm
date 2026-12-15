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
    int frame=0,previous=-1;
    for(int i=0;i<29000&&scene.stage<Scene::total;i++){
        scene.tick(1.f/60,route.next(scene));
        if(scene.stage==38&&previous==37){
            for(int j=0;j<90;j++){scene.flash=std::max(0.f,scene.flash-1.f/30.f);scene.time+=1.f/30;scene.pan=sinf(j*.046f)*.456f;[self saveShot:nil];}
            scene.pan=0;
        }
        int s=scene.stage;
        if(s!=previous){frame=0;previous=s;}
        // Each clip follows the same input-driven run and the campus paths.
        if(frame%2==0&&((s<=1)||(s==5)||(s==10)||(s==11&&frame<106)||
                        (s==13||s==14)||(s==18&&frame<210)||(s==20)||(s==21)||
                        (s==28&&frame<101)||s==30||s==31||(s==37&&frame>130&&frame<296)||
                        (s==45)||(s==47)||(s==49&&frame<120)||(s==51)||(s==52&&frame<157)||
                        (s==55&&frame<182)||(s==61)||(s==62))){
            [self saveShot:nil];
        }
        frame++;
    }
    if(scene.stage!=Scene::total)exit(4);
    for(int i=0;i<479;i++){
        [self saveShot:nil];scene.tick(1.f/30.f,{});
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
    g.arrive(Lunch,{-4.8f,-.2f},.39f);g.pitch=.16f;[self saveShot:@"Mensa"];
    g.arrive(Gym,{1,0},0);g.stage=5;g.clock=16;[self saveShot:@"Turnhalle"];
    g.arrive(Gym,{6.34f,0},.072f);g.pitch=.036f;[self saveShot:@"Freiwurf"];
    g.arrive(Forum,{-5.58f,0},0);g.stage=10;g.clock=36;[self saveShot:@"Forum"];
    g.arrive(Studio,{-.9f,0},.084f);g.stage=12;g.clock=42;[self saveShot:@"Atelier"];
    g.arrive(Yard,{13,-6,5.4f},0);g.stage=18;g.clock=54;g.pitch=.024f;[self saveShot:@"Auf-der-Bruecke"];
    g.arrive(Castle,{-4.88f,0},.12f);g.stage=20;g.clock=59;[self saveShot:@"Schlosszimmer"];
    g.arrive(Castle,{4.48f,0},.061f);g.stage=21;g.clock=61;[self saveShot:@"Zeitreise"];
    g.arrive(Yard,{-4.1f,-46,0},-.04f);g.stage=29;g.clock=89;g.pitch=.32f;[self saveShot:@"Pausenhof"];
    g.arrive(Yard,{74,-107,0},-see::pi*.5f);g.stage=36;g.clock=105;g.pitch=-.42f;g.zoom=2.27f;[self saveShot:@"Kirchturm"];
    g.tower=true;g.ascent=.531f;g.pan=0;g.stage=37;g.pitch=.15f;g.stairStep(0,{});[self saveShot:@"Treppe"];
    g.ascent=1;g.pan=.016f;g.stairStep(0,{});[self saveShot:@"Ausblick"];g.tower=false;
    g.arrive(Yard,{-32,12.6f,0},see::pi-.111f);g.stage=45;g.clock=147;g.gait=1;g.walk=1.3f;g.lap=.8f;[self saveShot:@"Staffel"];
    g.arrive(Yard,{-102,44,0},2.68f);g.stage=50;g.clock=159;g.gait=0;[self saveShot:@"Segel-AG"];
    g.arrive(Yard,{-83,59,0},1.197f);g.stage=51;g.clock=164;[self saveShot:@"Wassersport"];
    g.board();g.dinghy={{-34,86,-.42f},-2.67f,7.44f};g.cam=-1.52f;g.stage=55;g.clock=182;[self saveShot:@"Jolle"];
    g.arrive(Premiere,{-7.2f,0},0);g.stage=61;g.clock=205;[self saveShot:@"AD-Saal"];
    g.stage=Scene::total;g.clock=208.5f;g.showTime=6.17f;[self saveShot:@"Premiere"];
    g.showTime=14.18f;[self saveShot:@"Leinwand"];
}

@end
int main(int argc,char** argv){
    @autoreleasepool{
        [NSApplication sharedApplication];
        SeeView* view=[[SeeView alloc] initWithFrame:NSMakeRect(0,0,1280,720) device:MTLCreateSystemDefaultDevice()];
        view.paused=YES;[view setup];if(argc>1&&std::string(argv[1])=="--intro")[view introFilm];else if(argc>1&&std::string(argv[1])=="--highlights")[view highlights];else [view series];
    }
}
