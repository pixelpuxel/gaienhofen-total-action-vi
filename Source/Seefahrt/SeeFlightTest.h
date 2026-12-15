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
        if(g.reach()&&cue.action!=Walk){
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
        k.shift=!g.room&&flat(target,g.pos())>5;
        return k;
    }
};
}
