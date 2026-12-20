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
## on station move, update path 


bit of a lackluster plan but whatever, the fixes were kind of minor refactors to pathfinding nad a simple event so we are fine. the visual bug has been noted 
in a gh issue and will be solved at a later date.