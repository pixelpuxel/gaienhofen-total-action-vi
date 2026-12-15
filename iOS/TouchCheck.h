// Debug-only integration check. Exercise the same touch handlers as the live view.
@interface TestContact:NSObject
@property CGPoint point;
@property CGPoint previous;
@end
@implementation TestContact
-(CGPoint)locationInView:(UIView*)v{return self.point;}
-(CGPoint)previousLocationInView:(UIView*)v{return self.previous;}
@end
static bool touchCheck(TouchLayer *hud){
    Scene& g=*hud->game;Controls c(hud);
    auto press=[&](CGRect r,float dx=0,float dy=0){
        TestContact *contact=[TestContact new];
        contact.point=CGPointMake(CGRectGetMidX(r)+dx,CGRectGetMidY(r)+dy);
        [hud touchesBegan:[NSSet setWithObject:(UITouch*)contact] withEvent:nil];
        return contact;
    };
    auto release=[&](TestContact *contact){
        [hud touchesEnded:[NSSet setWithObject:(UITouch*)contact] withEvent:nil];
    };
    auto step=[&](){
        Keys k=hud->input;k.space=hud->tapped||hud->jumpFinger!=nil;
        if(!hud->stopped)g.tick(1.f/60,k);
        hud->input={};hud->tapped=false;
        if(hud->moveFinger)[hud moveStick:[hud->moveFinger locationInView:hud]];
    };
    auto tap=[&](CGRect r){release(press(r));step();};
    tap(c.action);
    if(g.opening())return false;
    auto stick=press(c.move,0,-24);
    auto look=press(CGRectMake(c.w*.68,c.h*.5,2,2));
    look.previous=look.point;look.point=CGPointMake(look.point.x+10,look.point.y);
    [hud touchesMoved:[NSSet setWithObject:(UITouch*)look] withEvent:nil];
    if(!hud->input.w||hud->input.look<=0)return false;
    release(look);tap(c.heading);
    for(int j=0;j<90&&!active(g);j++)step();
    release(stick);
    if(!active(g)||hud->input.w)return false;
    tap(c.action);if(g.stage!=1)return false;
    tap(c.pause);if(!hud->stopped)return false;
    tap(c.resume);if(hud->stopped)return false;
    tap(c.plan);if(!g.aerial)return false;
    tap(c.plan);if(g.aerial)return false;
    stick=press(c.move,0,-42);
    if(!hud->input.shift)return false;
    release(stick);tap(c.jump);
    if(g.velocity<=0)return false;
    tap(c.pause);tap(c.restart);if(!hud->confirm||!hud->stopped)return false;
    tap(c.restart);if(g.stage||hud->stopped)return false;
    return true;
}
