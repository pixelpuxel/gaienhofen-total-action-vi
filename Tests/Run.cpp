#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
using namespace see;
int main(){
    Scene g;g.init();assert(g.map.v.size()>1000000);
    for(auto room:{Lunch,Gym,Forum,Studio,Castle,Premiere}){
        g.enter(room);g.camera();g.draw();
        assert(g.room==room&&g.interiorFree(g.hero,.31f));
        assert(g.eye.z< -24&&g.eye.z> -36);
        assert(!g.clear(g.hero+V{0,10,0},0));
        for(auto& v:g.actors.v)assert(std::isfinite(v.p.x+v.p.y+v.p.z));
    }
    g.stage=Scene::total;
    for(float t:{.5f,3.8f,6.f,9.f}){
        g.showTime=t;g.camera();g.draw();
        assert(g.actors.v.size()>1000);
    }
    printf("World %zu triangles, all rooms and premiere passed.\n",g.map.v.size()/3);
}
