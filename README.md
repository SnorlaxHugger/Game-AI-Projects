# Game AI Projects

Three solo projects from CS380 (AI for Games) at DigiPen, 2026. Each one is
written in C++ on top of the course's AI framework.

The framework itself belongs to DigiPen, so it isn't included here. This repo
holds only the code I wrote.

## 1. Behaviour trees: Plinko

![Plinko](docs/plinko.gif)

I built a Plinko game after playing one at an arcade. You get 10 balls, and
clicking anywhere drops one from the top of the board. Balls fall with gravity
and knock out whatever they hit.

Four groups of agents run on their own behaviour trees:

- Two flocks of 25 birds flying in V formation, bouncing across the map
- Two groups of 25 school kids walking synchronised square paths in a 5 by 5 grid
- A hut that spawns cars which drive across the map
- A hut that listens for clicks and spawns the balls

Birds and kids that get hit drop out, wait about 3 seconds, then return to
their slot in the formation. I wrote the nodes to be reusable, so the despawn
and respawn nodes I made for the birds work for the kids too.

Code: [`behavior-trees/`](behavior-trees) (control flow, decorator and leaf
nodes, plus the `.bht` tree files)

## 2. A* pathfinding

![A* path with rubberbanding and smoothing](docs/pathfinding.png)

- A* with five heuristics: Octile, Chebyshev, Manhattan, Euclidean and an
  inconsistent one
- Rubberbanding to cut unneeded waypoints, and Catmull-Rom splines to smooth
  the path
- Speed work: a bucketed open list, a dirty-flag counter instead of clearing the
  whole grid each search, and each tile's legal neighbours packed into a single byte
- Extra credit: goal bounding, and Floyd-Warshall on the smaller maps

My final version took about 0.34x the reference solution's time on the standard
maps and 0.155x on the big maps.

Code: [`pathfinding/`](pathfinding)

## 3. Terrain analysis and occupancy maps

![Normalized propagation spreading out from a clicked tile](docs/occupancy.gif)

<img src="docs/visibility.png" alt="Openness map" width="49%"> <img src="docs/terrain-analysis.png" alt="Enemy searching and chasing the player" width="49%">

*Left: openness map. Right: the enemy's search map as it hunts and chases the player.*

- Openness and visibility maps, based on distance to walls and line of sight
- Per-agent vision, using a field-of-view cone that walls block
- Propagation of influence from a clicked tile, with a normalized version so the strongest tile always reads as full
- Occupancy maps that spread and decay over time, so an enemy keeps a rough
  idea of where the player might be after losing sight of them
- An enemy that searches the most likely spots, then chases once it sees the player

Code: [`terrain-analysis/`](terrain-analysis)

## Built with

C++, Visual Studio, DigiPen's CS380 AI framework (DirectX)
