#pragma once
#include "BehaviorNode.h"

class C_BetterSelectorXD : public BaseNode<C_BetterSelectorXD>
{
public:
    C_BetterSelectorXD();

protected:
    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};
