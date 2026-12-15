#include "../Source/Seefahrt/SeeGame.h"
#include <cassert>
int main() {
    see::Scene game;
    game.init();
    game.startIntro();
    auto frame = [&](see::Keys keys = {}) { game.tick(1.f/60, keys); };
    for (int i=0; i<330; ++i) frame();
    assert(game.opening() && game.clock==0);
    for (int i=0; i<25; ++i) frame();
    assert(!game.opening() && game.stage==0 && game.clock==0);
    frame({.intro=true});
    assert(game.opening());
    frame({.space=true});
    assert(!game.opening() && game.velocity==0);
    frame({.help=true});
    assert(game.briefing);
    frame({.plan=true});
    assert(game.aerial && game.photo==5 && !game.briefing);
    frame({.mapView=true});
    assert(!game.aerial);
    game.stage=3;
    game.clock=42;
    frame({.intro=true});
    for(int i=0;i<60;++i)frame();
    frame({.w=true});
    assert(!game.opening() && game.clock==42 && game.stage==3);
    frame({.restart=true});
    assert(game.stage==0 && game.clock==0);
}
