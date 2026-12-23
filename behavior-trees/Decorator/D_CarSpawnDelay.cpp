#include <pch.h>
#include "D_CarSpawnDelay.h"

D_CarSpawnDelay::D_CarSpawnDelay() : delay(2.f) {}

void D_CarSpawnDelay::on_enter()
{
    delay = 2.f;
    BehaviorNode::on_enter();
}

void D_CarSpawnDelay::on_update(float dt)
{
    //spawn car every 2sec
    delay -= dt;
    if (delay < 0.0f)
    {
        on_success();
    }
}