#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
using namespace see;
int main(){
    Scene g;g.init();
    auto tick=[&](Keys k){g.tick(1.f/60,k);};
    Keys e;e.use=true;
    tick(e);assert(g.stage==0);
    for(int i=0;i<80;i++)tick({.w=true});
    assert(g.reach());tick(e);assert(g.stage==1);
    float t=g.clock;
    tick({.help=true});tick({.w=true});assert(g.clock==t);
    tick({.help=true});tick({.restart=true});
    assert(g.room==Lunch&&g.clock==0);
    g.arrive(Gym,{7,0},0);g.stage=5;
    g.time=pi/6.92f;tick(e);assert(g.shot==0&&!g.basket);
    for(int i=0;i<75;i++)tick({});
    assert(g.shot<0&&g.stage==5);
    g.time=0;tick(e);
    for(int i=0;i<75;i++)tick({});
    assert(g.stage==6&&g.basket);
    g.arrive(Studio,{3,4},0);g.stage=12;
    tick(e);assert(g.stage==12);
    g.arrive(Studio,{3,-4},0);tick(e);assert(g.stage==13);
    g.arrive(Castle,{7,0},0);g.stage=21;g.time=pi/6.92f;tick(e);assert(g.stage==21);
    g.time=0;tick(e);assert(g.stage==22);
    g.arrive(Yard,{45,30},0);g.stage=Scene::total;
    tick(e);assert(g.mode==1);
    for(int i=0;i<60;i++)tick({.w=true});
    assert(g.car.speed>5&&g.wheelSpin!=0);tick(e);assert(g.mode==0);
    g.arrive(Yard,{81,66},0);tick(e);assert(g.mode==2);
    for(int i=0;i<180;i++)tick({.w=true});
    assert(g.boat.p.y<=102);tick({.reset=true});tick(e);assert(!g.mode);
    assert(!g.clear({108,34,0},1)&&!g.clear({61,103,0},2));
    assert(!g.clear({42,-148,0},0)&&!g.clear({-124,0,0},0));
    puts("Classroom puzzle, timed basketball, focus, car and boat controls passed.");
}
