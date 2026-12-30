## Issue 143 factory and builder scaffold 
this is a scaffold checkpoint to define the builders for everything we want to put in in terms of dogs, decorations, stations, etc.

so we can go through each category and list what needs building 
waiters 
- gianluca
- lionel 
- frank [change to gianmarco, make him like a tiny version of gianluca]
- rox - a blue heeler
- belle - a red heeler
- maxine - a borzoi
- boris - a bloodhound 
- ruby - a cocker spaniel 

customers
- hairy maclary
- bottomley potss
- schnitzel-von-krum
- muffin mclay
- jock
- trusty
- bull
- peg
- sprinkle 
- sookie
- ivy
- tex
- saba
- minnie
- molly
- snoopette
- zadie 

decorations 
- bottlebrush tree 
- cherry tomato plant 
- monsterra
- eucalyptus with a koala
-lemongrass
- galahs grazing
- koi pond 
- this is fine dog with the smoking skeleton
- lady and the tramp eating
- husky choir
- pisa dog statues 
- mum statue
- dog-balloon-clown
- fire hydrant 1
- fire hydrant 2
- doggie bags 
- the lady and the tramp cooks
- brother may i have some oats 
- steve le poisson as a body bulder
- the thinking cat statue 
- walter and ben pawdcast
- the thinking cat 
- mushrooms with eyes
- 
-
-cobblestone fences
-white picket fences
-brick wall fenece
stations
- the 6 schmoov tables 
- mahgonay wood table 
- milk crates
- 
food
- fish and a rice cake 
- risotto
- bird 
- charpoocherie board
- shishamo
- rabbit ear
- doggie bag
- escargo
- blueberries 
- pandoro
- bucket of pizzles
- sausage on a stick 
- t-bone
- pup cup
- bone buscuits
- haianese chicken rice
- knob of butter
- jambon beurre
- bunnings snag
- puppardelle ragu

the following scaffold is needed
- config enums
- config dimensions 
- sprite and hitbox buidlers
- ecs builders
- item encylopedia 
- factories

and the file path fields are needed tooo !!!!!!!!!!!!1

## lets do a bit more here, because this doesn't really do much ay
- food animations, lets trigger them. 


- some food art lets do it, you can do food art on this thing
- fix up assigning food art to their cook stations 

### food animatinos
i think the cleanest way is to give foods a state machine, then we can trigger their animation through a state change as many other entities do 
the table has the food right thorugh the storage component which is an entity. 
so we can have the customer table system trigger the food state transition too

. and then all it need do is play the animation non-looping and then it should finish on the empty plate frame

food states: base and eating
eating animation row is 1
transition event is order served 
transition is triggered in customer table system
only a one way transition

the animation is 4 frames, play is not repeated. once played it stops on the empty plate 


- build the state machien component in the food buildesr x 
- setup the animation buildesr for the food sprites  x 
- work in the actual food state transition in the customer table system, and state machine
- i think it needs to be a different event because order served 
- we should change it slightly, the waiter should food drop on the table and then 
cust table system should emit order served in response to the check, then the state machine  system can handle both indepedently

enabled - on hover -> hovered 
hovered - on hover -> enable
hovered - on disable -> disable 
the same event triggers the transition, the difference is the src and dst state 

and hten the hover system cleanup

state machien needs to listen to hover hud entity. it could handle the anim transition for prev and for new

then give the hover system a wrapper for unadding componetns 
- extend the button state machine to have the hover state 
- define the transition to and from behaviours for the food state machine adn new button hover

last piece is those hovering system warpper for the unregistering
## and for food art
- you know how to do sandwiches, so lets do jambon beurre and bunnings snag
- and pandoro too because its simple
- maybe doggie bag too.