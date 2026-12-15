#include "../Source/Seefahrt/SeeFlightTest.h"
#include <cstdio>
#include <cassert>
int main(){
    see::Scene game;
    game.init();
    see::TestRoute run;
    int seen=0;
    for(int i=0;i<18500&&game.stage<see::Scene::total;i++){
        int stage=game.stage;
        game.tick(1.f/60,run.next(game));
        seen|=1<<game.room;
        if(game.stage!=stage)printf("Stage %d at %.1f, %.1f  t=%.2f\n",game.stage,game.pos().x,game.pos().y,game.clock);
    }
    if(game.stage<see::Scene::total){
        printf("Blocked at %.1f,%.1f,%.1f stage %d\n",game.pos().x,game.pos().y,game.pos().z,game.stage);return 1;
    }
    assert(seen==127 && game.best>0 && game.room==see::Premiere);
    for(int i=0;i<641;i++)game.tick(1.f/60,{});
    assert(game.showTime>10);
}
