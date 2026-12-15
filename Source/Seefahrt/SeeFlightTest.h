#pragma once
#include "SeeGame.h"
namespace see {
struct TestRoute {
    int steps=0;
    Keys next(const Scene& g){
        Keys k;steps++;
        if(g.opening()){k.space=true;return k;}
        if(g.stage>=Scene::total)return k;
        const auto& cue=g.cue();
        if(g.tower){k.w=g.ascent<.999f;k.use=!k.w;return k;}
        if(g.sailing()){
            auto delta=g.goal()-g.dinghy.p;
            float a=atan2f(delta.y,delta.x)-g.dinghy.yaw;
            a=atan2f(sinf(a),cosf(a));
            k.a=a<-.038f;k.d=a>.038f;
            k.w=fabsf(a)<.46f;
            k.space=fabsf(a)>.61f&&fabsf(g.dinghy.speed)>2.f;
            if(cue.action==Moor&&g.atSlip())k.use=true;
            return k;
        }
        if(g.reach()&&cue.action==Hop){k.space=true;return k;}
        if(g.reach()&&cue.action!=Walk&&cue.action!=Sprint){
            k.use=cue.action==Shoot?g.shot<0&&g.greenZone():cue.action!=Develop||g.greenZone();
            return k;
        }
        V target=g.goal();
        if(g.stage==7&&g.hero.x< -14)target={-6,7.95f,0};
        if(g.stage==7&&g.hero.x>=-14&&g.hero.y<7.3f)target={-12,7.95f,0};
        V q=target-g.pos();
        float angle=atan2f(q.y,q.x)-g.cam;
        angle=atan2f(sinf(angle),cosf(angle));
        k.look=clamp(angle,-.071f,.071f);
        k.w=fabsf(angle)<.155f;
        k.shift=!g.room&&(cue.action==Sprint||flat(target,g.pos())>5);
        return k;
    }
};
}
