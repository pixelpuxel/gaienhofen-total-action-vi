float gait=0;
void runner(V p,float yaw,float phase,Color shirt){
    Mesh& m=actors;m.at(p,yaw);
    Bodywork b(m,eye);
    float motion=gait*sinf(phase);
    float air=clamp(fabsf(velocity)*.35f,0,1);
    float bob=.043f*gait*fabsf(cosf(phase))+.005f*sinf(time*2.9f);
    V hip{0,0,.884f+bob},chest=hip+V{gait*.068f,.022f*motion,.371f};
    V head=chest+V{.041f,.009f*motion,.361f};
    constexpr Color skin=0xc58664,navy=0x203044,denim=0x334962,sole=0xdedbc8;
    b.ball(hip,{.155f,.176f,.137f},denim,14,8,.01f,.75f);
    b.ball(chest-up*.104f,{.169f,.217f,.29f},shirt,18,10,.08f,.75f);
    b.ball(chest-up*.308f,{.18f,.207f,.043f},tint(shirt,.73f),14,6);
    b.ball(chest+up*.125f,{.165f,.224f,.095f},tint(shirt,.89f),16,8);
    b.ball(chest+V{-.152f,0,.077f},{.125f,.212f,.109f},shirt,16,7);
    m.bar(chest+up*.124f,head-up*.059f,.082f,skin,14);
    b.ball(head,{.122f,.111f,.16f},skin,18,12);
    b.ball(head+V{.117f,0,-.015f},{.025f,.023f,.031f},skin,10,6);
    b.ball(head+V{-.038f,0,.034f},{.112f,.118f,.135f},0x432d24);
    for(int k=0;k<11;k++){
        V q=head+dir(1.42f+.343f*k)*.113f;
        b.ball(q-up*(.028f+.014f*sinf(k*57.f)),{.031f,.036f,.052f},k%2?0x42281b:0x36211b,7,5);
    }
    b.ball(head+up*.116f,{.151f,.143f,.111f},navy,20,10,.18f,.84f);
    b.ball(head+V{.13f,0,.083f},{.135f,.141f,.014f},0x223958,20,6);
    b.ball(head+up*.227f,{.018f,.018f,.012f},gold,8,4);
    b.ball(head+V{-.145f,0,.098f},{.011f,.069f,.024f},0x18202d);
    m.bar(head+V{-.151f,-.044f,.105f},head+V{-.151f,.044f,.105f},.009f,gold);
    b.ball(chest+V{-.215f,0,-.134f},{.117f,.179f,.217f},navy,18,10,.18f,.64f);
    b.ball(chest+V{-.306f,0,-.206f},{.059f,.146f,.117f},0x385373,16,8,.18f,.61f);
    m.bar(chest+V{-.36f,-.12f,-.146f},chest+V{-.36f,.12f,-.146f},.009f,gold);
    for(float side:{-1.f,1.f}){
        m.bar(chest+V{-.35f,0,-.039f},chest+V{-.34f,.041f*side,.019f},.009f,white);
        b.ball(head+V{0,.111f*side,-.027f},{.024f,.02f,.042f},skin,10,6);
        b.ball(head+V{.11f,side*.046f,.008f},{.011f,.011f,.013f},0x302722,8,6);
        b.trim([&](float f){return chest+V{-.14f+.281f*f,side*.145f,.116f+.085f*sinf(f*pi)};},8,.027f,navy);
        float swing=motion*side;
        V thigh=hip+V{0,.097f*side,0};
        V foot{.307f*swing+air*side*.17f,.112f*side,.089f+gait*.184f*std::max(0.f,-cosf(phase)*side)+air*.113f};
        V shin=foot-thigh;
        V knee=(thigh+foot)*.5f+V{-shin.z,0,shin.x}.unit()*sqrtf(std::max(.0003f,.423f*.423f-shin.dot(shin)*.25f));
        m.tube(thigh,knee,.108f,.073f,denim,14);
        b.ball(knee,{.081f,.077f,.083f},denim);
        m.tube(knee,foot,.079f,.052f,0x293950,14);
        m.tube(foot+up*.049f,foot+up*.1f,.061f,.063f,navy);
        b.ball(foot+V{.054f,0,-.056f},{.151f,.076f,.034f},sole,16,6,.12f,.64f);
        b.ball(foot+V{.047f,0,-.008f},{.144f,.074f,.061f},0xf5ebce,16,7,.13f,.72f);
        m.bar(foot+V{.023f,.07f*side,-.025f},foot+V{.07f,.07f*side,.012f},.011f,0xcd5823);
        V shoulder=chest+V{-.031f*swing,.204f*side,.057f};
        V elbow=shoulder+V{-.041f-.218f*swing,.048f*side,-.287f+.106f*fabsf(swing)};
        V hand=elbow+V{.098f+.075f*gait-.125f*swing,.012f*side,-.268f+.182f*gait-.123f*swing+air*.13f};
        b.ball(shoulder,{.089f,.091f,.091f},shirt);
        b.ball(elbow,{.075f,.074f,.076f},tint(shirt,.89f));
        m.tube(shoulder,elbow,.092f,.073f,shirt,14);
        m.tube(elbow,hand,.079f,.052f,shirt,14);
        m.bar(hand,hand+(elbow-hand)*.14f,.056f,tint(shirt,.62f),10);
        b.ball(hand+(hand-elbow).unit()*.066f,{.057f,.044f,.079f},skin);
    }
}
