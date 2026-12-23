#include <pch.h>
#include "D_BallDropDelay.h"

D_BallDropDelay::D_BallDropDelay() : delay(0.25f) 
{

}

void D_BallDropDelay::on_enter()
{
    delay = 0.25;
    BehaviorNode::on_enter();
}

void D_BallDropDelay::on_update(float dt)
{
    delay -= dt;

    if (delay < 0.0f)
    {
        on_success();
    }
}
