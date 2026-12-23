#include <pch.h>
#include "D_RespawnTimer.h"

D_RespawnTimer::D_RespawnTimer() : delay(0.25f)
{

}

void D_RespawnTimer::on_enter()
{
    delay = 5;
    BehaviorNode::on_enter();
}

void D_RespawnTimer::on_update(float dt)
{
    delay -= dt;

    if (delay < 0.0f)
    {
        on_success();
    }
}
