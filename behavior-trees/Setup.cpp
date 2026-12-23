#include <pch.h>
#include "Projects/ProjectOne.h"
#include "Agent/CameraAgent.h"

void ProjectOne::setup()
{
    // Create an agent (using the default "Agent::AgentModel::Man" model)
    //auto man = agents->create_behavior_agent("ExampleAgent", BehaviorTreeTypes::Example);

    // You can change properties here or at runtime from a behavior tree leaf node
    // Look in Agent.h for all of the setters, like these:
    // man->set_color(Vec3(1, 0, 1));
    // man->set_scaling(Vec3(7,7,7));
    // man->set_position(Vec3(100, 0, 100));
       

    // Create an agent with a different 3D model:
    // 1. (optional) Add a new 3D model to the framework other than the ones provided:
    //    A. Find a ".sdkmesh" model or use https://github.com/walbourn/contentexporter
    //       to convert fbx files (many end up corrupted in this process, so good luck!)
    //    B. Add a new AgentModel enum for your model in Agent.h (like the existing Man or Tree).
    // 2. Register the new model with the engine, so it associates the file path with the enum
    //    A. Here we are registering all of the extra models that already come in the package.
    Agent::add_model("Assets\\tree.sdkmesh", Agent::AgentModel::Tree);
    Agent::add_model("Assets\\car.sdkmesh", Agent::AgentModel::Car);
    Agent::add_model("Assets\\bird.sdkmesh", Agent::AgentModel::Bird);
    Agent::add_model("Assets\\ball.sdkmesh", Agent::AgentModel::Ball);
    Agent::add_model("Assets\\hut.sdkmesh", Agent::AgentModel::Hut);
    // 3. Create the agent, giving it the correct AgentModel type.
    //auto tree = agents->create_behavior_agent("ExampleAgent2", BehaviorTreeTypes::Example, Agent::AgentModel::Tree);
    //// 4. (optional) You can also set the pitch of the model, if you want it to be rotated differently
    //tree->set_pitch(PI / 2);
    //// 5. (optional) Set other aspects to make it start out correctly
    //tree->set_color(Vec3(0, 0.5, 0));   // Set the tree to green

    // Make ball appear
    //auto ball = agents->create_behavior_agent("ball ball", BehaviorTreeTypes::Example, Agent::AgentModel::Ball);
    //ball->set_position(Vec3(0,30,85)); // x is top left, z is bottom right
    //ball->set_scaling(0.125);

    // School Kids ig? XD
    int kids_start_pos_x = 10, kids_start_pos_z = 15;
    int second_kids_start_pos_x = 10, second_kids_start_pos_z = 85;
    double kids_spacing = 1.5;

    for (int i = 0; i < 5; ++i)
    {
        static double starting_pos_z = kids_start_pos_z;
        double starting_pos_x = kids_start_pos_x;

        for (int j = 0; j < 5; ++j)
        {

            auto man = agents->create_behavior_agent("ExampleAgent", BehaviorTreeTypes::SchoolKidsWalking);
            man->set_position(Vec3(starting_pos_x, 0, starting_pos_z));
            man->set_scaling(0.50);

            starting_pos_x += kids_spacing;
        }

        starting_pos_z += kids_spacing;
    }

    // SECOND ROW OF KIDS XD
    for (int i = 0; i < 5; ++i)
    {
        static double second_starting_pos_z = second_kids_start_pos_z;
        double starting_pos_x = second_kids_start_pos_x;

        for (int j = 0; j < 5; ++j)
        {

            auto man = agents->create_behavior_agent("ExampleAgent", BehaviorTreeTypes::SchoolKidsWalkingRight);
            man->set_position(Vec3(starting_pos_x, 0, second_starting_pos_z));
            man->set_scaling(0.50);

            starting_pos_x += kids_spacing;
        }

        second_starting_pos_z += kids_spacing;
    }



    // Make a flock of birds. 1 leader first then V formation
    int bird_start_pos_x = 50, bird_start_pos_y = 25;
    int bird_pos_x = 1, bird_pos_z = 1;
    double bird_size = 0.00125;
    
    auto bird_leader = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
    bird_leader->set_position(Vec3(bird_start_pos_x, 0, bird_start_pos_y));
    bird_leader->set_yaw(-PI / 2);           // make them rotate right if its -PI, left if its PI
    bird_leader->set_scaling(bird_size);

    for (int i = 0; i < 12; ++i)
    {
        auto bird_left = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
        bird_left->set_position(Vec3(bird_start_pos_x + bird_pos_x, 0, bird_start_pos_y - bird_pos_z));
        bird_left->set_scaling(bird_size);
        bird_left->set_yaw(-PI / 2);

        auto bird_right = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
        bird_right->set_position(Vec3(bird_start_pos_x - bird_pos_x, 0, bird_start_pos_y - bird_pos_z));
        bird_right->set_scaling(bird_size);
        bird_right->set_yaw(-PI / 2);

        bird_pos_x += 1;
        bird_pos_z += 1;
    }


    // 2nd flock of birds
    int second_bird_start_pos_x = 80, second_bird_start_pos_y = 85;
    int second_bird_pos_x = 1, second_bird_pos_z = 1;

    auto second_bird_leader = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
    second_bird_leader->set_position(Vec3(second_bird_start_pos_x, 0, second_bird_start_pos_y));
    second_bird_leader->set_yaw(-PI / 2);
    second_bird_leader->set_scaling(bird_size);

    for (int i = 0; i < 12; ++i)
    {
        auto bird_left = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
        bird_left->set_position(Vec3(second_bird_start_pos_x + second_bird_pos_x, 0, second_bird_start_pos_y - second_bird_pos_z));
        bird_left->set_scaling(bird_size);
        bird_left->set_yaw(-PI / 2);

        auto bird_right = agents->create_behavior_agent("birdy", BehaviorTreeTypes::BirdyVFormation, Agent::AgentModel::Bird);
        bird_right->set_position(Vec3(second_bird_start_pos_x - second_bird_pos_x, 0, second_bird_start_pos_y - second_bird_pos_z));
        bird_right->set_scaling(bird_size);
        bird_right->set_yaw(-PI / 2);

        second_bird_pos_x += 1;
        second_bird_pos_z += 1;
    }


    // A hut that acts as our spawner for the ball XD
    auto ball_spawner = agents->create_behavior_agent("ball_spawner", BehaviorTreeTypes::BallBHT, Agent::AgentModel::Hut);
    ball_spawner->set_position(Vec3(7, 30, 48));
    ball_spawner->set_scaling(0.35f);

    auto car_spawner = agents->create_behavior_agent("car_spawner", BehaviorTreeTypes::CarBHT, Agent::AgentModel::Hut);
    car_spawner->set_position(Vec3(17, 30, 55.5));
    car_spawner->set_scaling(0.35f);
    car_spawner->set_yaw(PI);





    // You can technically load any map you want, even create your own map file,
    // but behavior agents won't actually avoid walls or anything special, unless you code
    // that yourself (that's the realm of project 2)
    terrain->goto_map(0);

    // You can also enable the pathing layer and set grid square colors as you see fit.
    // Works best with map 0, the completely blank map
    terrain->pathLayer.set_enabled(true);
    terrain->pathLayer.set_value(0, 0, Colors::Red);

    // Camera position can be modified from this default
    auto camera = agents->get_camera_agent();
    //camera->set_position(Vec3(-62.0f, 70.0f, terrain->mapSizeInWorld * 0.5f));
    //camera->set_pitch(0.610865); // 35 degrees
    
    camera->set_position(Vec3(terrain->mapSizeInWorld * -0.20f, 120.0f, terrain->mapSizeInWorld * 0.5f)); // make cam pos in the middle, its x,y,z for the arguments 
    camera->set_pitch(1.1); 



    // Sound control (these sound functions can be kicked off in a behavior tree node - see the example in L_PlaySound.cpp)
    audioManager->SetVolume(0.5f);
    audioManager->PlaySoundEffect(L"Assets\\Audio\\retro.wav");
    // Uncomment for example on playing music in the engine (must be .wav)
    // audioManager->PlayMusic(L"Assets\\Audio\\motivate.wav");
    // audioManager->PauseMusic(...);
    // audioManager->ResumeMusic(...);
    // audioManager->StopMusic(...);
}