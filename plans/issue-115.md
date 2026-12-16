
### see notes in book for the setup of the animation system
didn't realise there was already an implementation of it. its some ai slop so we're going to rewrite it properly/


i think instead of an encylopedia and then building copies, we can just have the naimation system directly modify the naimations on the sprite since that infra already exists

we just have to:
    -> flesh out the animation builders
    -> integrate the animation struct  data into the class to make sure it knows the spped, start frame and end frame
    -> incorporate the animation builders into the sprite builder

we have a way of starting and stopping animations but no way of switching animations.
this should happen on create and destroy. create switches to the new one [the animation index] and destroy switches back to the previsou one. that could work ? 

- build the animations for buttons and for food. then test wit hthe page changing buttons as we have the art for that

## for tomorrow
- extend the animation builders and config to foods 
- setup triggering animations for button hovering x 
- making the animation art for button clicking 
- adjust the attributes lists to just be vectors since we dont need the frames and animations in that way and its just quite verbose a vector2 would be easier to read x 
- 
- then upon testing and some extra food art, we have a slice 
- do shishamo, charpoocherie and doggie bag. maybe the way to do it is to make several variants and then have it pick one at random
### also including lunch art 
- more recipes including the tiger pie, the bucket of pizzles, the foot fetish (chicken foot, rabbit paw, cow / horse hoof)
- bone biscuits
- pup cup
- espresso
- boiled chicken
- risotto
- carbonara
-bird
- sausage on a stick
- pork knuckles
- lemongrass - make a larger versoin of the plant, and then use a scaled version for the food
- mutton
- muttoff
- prozac x
- charpoocherie board
- parmigiano
- shishamo
- rabbit foot
- brisket leftovers
- steak leftovers 
- maybe hte leftovers can be a doggie bag item, and then they open into one of them randomly ooo yueah
- escargot
-blueberries x
-apuperol spritz x 
-

and some decorations
- remy grinding on the soup pot with a skateboard.
- we're all just blokcing the street ?
- tennis ball croquembouche maybe the tennis ball should
- fix the gargoyle numbers and bump them up, and some depth, some weight
- shrimp frying some rice 
- eir animations too ? or atleast the art for them
- the pisa dogs
- maybe liek a stainless steel kitchen shelf, and copper pans and pots ? 
- la tour pizzel
- the balatro joker with inflatable balloon dogs

### and some robot cleanup 
- config file organisation - should be in a config folder 
- const correctess for event data - should all be const since they are read only by the event consumer
- and clean up warnings



