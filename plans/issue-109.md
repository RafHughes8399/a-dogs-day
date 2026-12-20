### Issue 109 Movement Overhail
testing has revaled that there are some short comings with the movement and graph representation. the following changes are needed:
1. node free movements for dogs
2. rounded cell representation for entity dimensions that are not full edge weights
3. and then when stations are moved, the dog path should recalibrate

### node free dog movement 
the algorithm already supports this pretty much. all we need to do is adjust the final path returned to the dog
solved pretty much

## rounded cell representation
i think this is already the case. need to double check with graph representation visualised

and some occupancy logic checks need to be put into place:

the self entity and the destination entity should be excluded, so we can let them move further into the station for interaction

ALSO NOTE THE FOOD OFFSET BUG ON CREATION WHEN PULLING FROM THE COUNTER


bit of a lackluster plan but whatever, the fixes were kind of minor refactors to pathfinding nad a simple event so we are fine. the visual bug has been noted 
in a gh issue and will be solved at a later date.

## on station move, update path
this also considers selling and storing. 
all three should be gated on an interaction check. if a dog is currently interacting, then they cannot be sold, moved or stored

for the case of moving decorations the following must happen
- on pickup pause all paths to the entity
- on drop resume and recalculate all paths to the entity

our lives become easier if the movement system stores pointers to all current paths. i dont think actually. i think it is simpler if a path can be stopped and started itself. so the path manages that field

first the interactoin gate is simple enough

on sold and stored decorations we need to cancel paths to