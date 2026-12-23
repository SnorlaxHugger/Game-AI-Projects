#pragma once

// Include all node headers in this file

// Example Control Flow Nodes
#include "ControlFlow/C_ParallelSequencer.h"
#include "ControlFlow/C_RandomSelector.h"
#include "ControlFlow/C_Selector.h"
#include "ControlFlow/C_Sequencer.h"

// Student Control Flow Nodes
#include "ControlFlow/C_BetterSelectorXD.h"


// Example Decorator Nodes
#include "Decorator/D_Delay.h"
#include "Decorator/D_InvertedRepeater.h"
#include "Decorator/D_RepeatFourTimes.h"

// Student Decorator Nodes
#include "Decorator/D_BallDropDelay.h"
#include "Decorator/D_RespawnTimer.h"
#include "Decorator/D_CarSpawnDelay.h"


// Example Leaf Nodes
#include "Leaf/L_CheckMouseClick.h"
#include "Leaf/L_Idle.h"
#include "Leaf/L_MoveToFurthestAgent.h"
#include "Leaf/L_MoveToMouseClick.h"
#include "Leaf/L_MoveToRandomPosition.h"
#include "Leaf/L_PlaySound.h"

// Student Leaf Nodes
#include "Leaf/L_BirdyFlyRight.h"
#include "Leaf/L_BirdyFlyLeft.h"
#include "Leaf/L_EdgeCheck.h"
#include "Leaf/L_BallSpawn.h"
#include "Leaf/L_CheckMouseClickOnce.h"
#include "Leaf/L_BallGravity.h"
#include "Leaf/L_Despawn.h"
#include "Leaf/L_BallCollision.h"
#include "Leaf/L_OtherCollision.h"
#include "Leaf/L_BallCounter.h"
#include "Leaf/L_HumanSquarePath.h"
#include "Leaf/L_FakeDespawn.h"
#include "Leaf/L_FakeRespawn.h"
#include "Leaf/L_HumanSquarePathRight.h"
#include "Leaf/L_CarMovement.h"
#include "Leaf/L_CarSpawner.h"
#include "Leaf/L_BallCollision_Car.h"