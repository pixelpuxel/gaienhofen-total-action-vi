#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
using namespace see;
int main(){
    Scene g;g.init();g.draw();printf("World %zu triangles / dynamic %zu\n",g.map.v.size()/3,g.actors.v.size()/3);
    auto step=[&](Keys k={}){g.tick(.016f,k);g.draw();};
    Keys use;use.use=true;
    Keys w;w.w=true;
    V old=g.hero;for(int i=0;i<60;i++)step(w);
    assert(flat(g.hero,old)>4);
    assert(!g.clear({63,0,0},0)&&!g.clear({45,80,0},1)&&!g.clear({81,65,0},2));
    g.hero={47,-6,5.49};step();assert(g.stage==1);
    g.hero={45,30,.09};step(use);assert(g.mode==1&&g.stage==2);
    for(int i=0;i<50;i++)step(w);
    assert(g.car.speed>5);
    for(int i=2;i<=9;i++){
        V start=i==2?g.car.p:g.route[i-1];
        for(int t=0;t<=100;t++){
            V q=start+(g.route[i]-start)*(t*.01f);
            assert(g.clear(q,1));
            g.car.p=q;step();
        }
        assert(g.stage==i+1);
    }
    step(use);assert(!g.mode);
    for(float y=37;y<=67;y+=.1f)assert(g.clear({81,y,.1f},0));
    g.hero={81,66,.09};step(use);assert(g.mode==2&&g.stage==11);
    for(int i=11;i<16;i++){
        V start=g.route[i-1];
        for(int t=0;t<=100;t++){
            V q=start+(g.route[i]-start)*(t*.01f);
            assert(g.clear(q,2));
            g.boat.p=q;step();
        }
        assert(g.stage==i+1);
    }
    assert(g.best>0);printf("Route complete %.2f s (simulated)\n",g.best);
    g.boat.p={77,66,-.42f};step(use);assert(!g.mode);
    for(auto c:g.coins){g.hero=c+up*.09f;step();}
    assert(g.stamps==255);g.reset();assert(g.stamps==255&&g.stage==0);
}
