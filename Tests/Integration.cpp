#include "../Source/Seefahrt/SeeFlightTest.h"
#include <cstdio>
int main(){
    see::Scene game;
    game.init();
    see::TestRoute run;
    for(int i=0;i<15000&&game.stage<see::Scene::total;i++){
        int stage=game.stage;
        game.tick(1.f/60,run.next(game));
        if(game.stage!=stage)printf("Stage %d at %.1f, %.1f\n",game.stage,game.pos().x,game.pos().y);
    }
    if(game.stage<see::Scene::total){
        printf("Blocked at %.1f,%.1f,%.1f stage %d\n",game.pos().x,game.pos().y,game.pos().z,game.stage);return 1;
    }
    return 0;
}
