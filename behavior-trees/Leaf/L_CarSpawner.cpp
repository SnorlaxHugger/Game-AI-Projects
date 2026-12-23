#include <pch.h>
#include  "L_CarSpawner.h"
#include "Projects/ProjectOne.h"

L_CarSpawner::L_CarSpawner(): Pos(0,10,50)
{

}

void L_CarSpawner::on_enter()
{
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_CarSpawner::on_update(float dt)
{
    //VroomVroom
    auto car = agents->create_behavior_agent("car", BehaviorTreeTypes::CarMoving, Agent::AgentModel::Car);
    car->set_position(Vec3(5,0,120)); 
    car->set_scaling(0.35f);
    car->set_yaw(0);

    on_success();
}
