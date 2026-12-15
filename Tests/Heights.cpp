#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
using namespace see;
int main(){
    Scene g;g.init();g.arrive(Yard,{9,-6,5.4f},0);
    auto walk=[&](V target){
        for(int i=0;i<960&&flat(g.hero,target)>.09;i++){
            V d=target-g.hero;
            Keys key;key.look=atan2f(d.y,d.x)-g.cam;key.w=true;
            g.tick(1.f/60,key);
        }
        for(int i=0;i<60;i++)g.tick(1.f/60,{});
        if(flat(g.hero,target)>.12f||fabsf(g.hero.z-target.z)>.12f){
            printf("Blocked %.2f %.2f %.2f -> %.2f %.2f %.2f\n",g.hero.x,g.hero.y,g.hero.z,target.x,target.y,target.z);abort();
        }
    };
    walk({26,-6,5.49f});assert(!g.clear({26,-3,5.49f},0));
    walk({47,-6,5.49f});walk({47,27,.09f});walk({37,15,.09f});walk({30,-6,.09f});
    assert(g.hero.z<.2f);
    walk({12,-6,.09f});walk({12,8,.09f});walk({-5.5f,8,.09f});
    walk({-5.5f,-6,5.49f});walk({47,-6,5.49f});
    walk({47,27,.09f});walk({47,-5,5.49f});
    Keys k;k.photo=true;for(int i=1;i<=8;i++){g.tick(.016f,k);assert(g.aerial&&g.photo==i%8);assert((g.eye-g.aim).len()>8);}
    k={};k.mapView=true;g.tick(.016f,k);assert(!g.aerial);
    puts("Bridge, lower path, both flights of stairs, photo views passed.");
}
