#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
#include <cstdlib>
using namespace see;
int main(){
    Scene g;g.init();
    auto tick=[&](Keys k){g.tick(1.f/60,k);};
    auto go=[&](V target,float radius){
        int steps=0;
        while(flat(g.pos(),target)>radius){
            V q=target-g.pos();
            float offset=atan2f(q.y,q.x)-(g.mode?g.heading:g.cam);
            offset=atan2f(sinf(offset),cosf(offset));
            Keys k;
            if(g.mode==0){
                k.look=clamp(offset,-.045,.045);
                k.w=fabsf(offset)<.4f;k.shift=flat(target,g.pos())>5;
            }else{
                k.a=offset<-.035f;k.d=offset>.035f;
                float speed=g.mode==1?g.car.speed:g.boat.speed;
                float wanted=std::min(clamp(23-26*fabsf(offset),3,23),clamp(flat(target,g.pos())*.66f,3,23));
                k.w=speed<wanted;k.space=speed>wanted+1;
            }
            tick(k);
            if(++steps>2400){
                printf("Stuck stage %d at %.1f %.1f aiming for %.1f %.1f\n",g.stage,g.pos().x,g.pos().y,target.x,target.y);
                exit(1);
            }
        }
        printf("Reached %.1f, %.1f in %.1f s. Stage %d\n",target.x,target.y,steps/60.f,g.stage);
    };
    Keys e;e.use=true;
    go(g.goal(),.85f);assert(g.stage==1);
    go(g.goal(),2.85f);tick(e);assert(g.mode==1);
    for(int i=2;i<=9;i++){
        go(g.goal(),3);assert(g.stage==i+1);
    }
    tick(e);assert(g.mode==0);
    go({81,46,0},.3f);go({81,66,0},.5f);tick(e);assert(g.mode==2);
    for(int i=11;i<16;i++){
        go(g.goal(),4);assert(g.stage==i+1);
    }
    assert(g.best>0);printf("Race completed in %.2fs\n",g.best);
    go({77,73,0},.7f);tick(e);assert(g.mode==0);
}
