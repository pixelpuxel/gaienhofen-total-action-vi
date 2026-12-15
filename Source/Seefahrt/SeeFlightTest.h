#pragma once
#include "SeeGame.h"

namespace see {
// Drive the normal simulation with the same keys that the player uses.
// One integration test can therefore run both in the headless C++ test and in UE.
struct TestRoute {
    bool approachedPier=false;
    int lastGate=0;
    int steps=0;
    int last=-1;
    int ticksInStage=0;
    Keys next(const Scene& g) {
        Keys k;
        steps++;
        if(g.stage!=last){last=g.stage;ticksInStage=0;}
        ticksInStage++;
        V target=g.goal();
        if(g.stage==1&&g.mode==0&&flat(g.pos(),g.car.p)<2.95f){k.use=true;return k;}
        if(g.mode==1&&g.stage>=3&&g.stage<=10&&lastGate<g.stage-1){
            auto gate=g.route[g.stage-1];
            if(flat(g.pos(),gate)<=3)lastGate=g.stage-1;
            else target=gate;
        }
        if(g.stage==10){
            if(g.mode==1){
                if(flat(g.pos(),g.route[9])<2.8f){k.use=true;return k;}
                target=g.route[9];
            }else{
                if(flat(g.pos(),{81,46,0})<.45f)approachedPier=true;
                target=approachedPier?V{81,66,0}:V{81,46,0};
                if(approachedPier&&flat(g.pos(),target)<.5f){k.use=true;return k;}
            }
        }
        V q=target-g.pos();
        float angle=atan2f(q.y,q.x)-(g.mode?g.heading:g.cam);
        angle=atan2f(sinf(angle),cosf(angle));
        if(!g.mode){
            k.look=clamp(angle,-.045f,.045f);
            k.w=fabsf(angle)<.35f;k.shift=flat(target,g.pos())>5;
        }else{
            k.a=angle<-.035f;k.d=angle>.035f;
            float speed=g.mode==1?g.car.speed:g.boat.speed;
            float wanted=std::min(clamp(23-26*fabsf(angle),3,23),clamp(flat(target,g.pos())*.66f,3,23));
            k.w=speed<wanted;k.space=speed>wanted+1;
        }
        return k;
    }
};
}
