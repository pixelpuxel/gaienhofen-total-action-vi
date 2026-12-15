#include "../Source/Seefahrt/SeeFlightTest.h"
#include <cstdio>
#include <cassert>
int main(){
    see::Scene game;
    game.init();
    see::TestRoute run;
    int seen=0;bool gallery=false,boat=false;
    float highest=0;
    for(int i=0;i<18500&&game.stage<see::Scene::total;i++){
        int stage=game.stage;
        game.tick(1.f/60,run.next(game));
        seen|=1<<game.room;
        gallery|=game.tower&&game.ascent>.999f;
        boat|=game.sailing();
        if(game.sailing())assert(game.pos().x>=-80.1f&&game.pos().x<=-8&&game.pos().y<=101&&game.pos().y>=55);
        if(game.tower)highest=std::max(highest,game.hero.z);
        if(game.stage!=stage)printf("Stage %d at %.1f, %.1f  t=%.2f\n",game.stage,game.pos().x,game.pos().y,game.clock);
    }
    if(game.stage<see::Scene::total){
        printf("Blocked at %.1f,%.1f,%.1f stage %d\n",game.pos().x,game.pos().y,game.pos().z,game.stage);return 1;
    }
    assert(seen==127 && game.best>0 && game.room==see::Premiere);
    for(int i=0;i<981;i++)game.tick(1.f/60,{});
    assert(game.showTime>16&&gallery&&boat&&highest>22&&game.fastest>0);
    printf("Tower %.1fm, relay %.2fs, dinghy returned, premiere %.2fs\n",highest,game.fastest,game.best);
}
