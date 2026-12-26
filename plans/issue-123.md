# Issue 123 : Customer Leaving and Eating 
consider the sub issues individually in turn

## Issue 134 Eating System Scaffold
i would like it to be a new system but it seems somewhat already basked into the customer table system. atp lets just keep this ball rolling. learning is doing. so let's just do 

just fucking do

the key thing that we need is pairing the waiter, table and customer ids and we do that through the customer table system. the waiter knows what table it serves through the interaction and 
the table knows what customer is sitting at it through the registered table

a dog at a table is either waiting to eat, eating or finsihed eating 

 we have to:
- trigger eating 
- update eating progress
- trigger leaving

### trigger eating
simple enough. emit and listen for the order served event. The scaffold already exists for listening, just need to verify if the event emission is established. 
> verify this in the waiter table interaction

all customers will share the eating duration. can set it up in a config variable. 

i think instead of a state machine we can store the eating duration as a float
and then an eating status as a bool_

when the on order served event is carried flip the bool.

i like the idea of only having the list of active entities and then inserting and removing as needed rather than iterating over the whole set. because it could very well often be a small subset of tables that are active at a given point. The insertion and deletion would be cheaper than the constant iteration over the whole set.

insertion is basically free anyway. 

so we define a new class call it active table. it knows the customer id, the table id, and the aeting duration.

then we dont need the eating_ bool actually.

the system then ticks the active tables only and the event just appeends it to the list
the update method should iterate over all tables and then. 

consider this:
all tables have the same eating duration and they are inserted chronologically. so it would always be the frontmost element that finishes first. 

> given this approach the eating system could be its own thing. 
 

#### so to summarise cleanly. 
- the eating system is an independent system
- it tracks active tables wherre the customer has been served and is eating. an active table carries the customer id, the table id and the elapsed duration
- on order served in customer table system, inserts the table into the eating system
- the eating system update method, increments the eating duration for all active tables
- it marks the indices of the  tables that finish eating in that frame

- for the tables that finish eating in that frame. an customer finsihed eating event is emitted and the table is dropped from the active table list 
- the customer table systme listens for such an event then handles the pathfinding assignment for that customer to leave

## Issue 135 Customer Leaving 
at a high level, listen for custoemrs finsihed eating events. then set the customer path with a checkpoint through the entrace and  pick one of the exit points to navigate to

simple enough. the path picking and assigning infra already exists. you're just doing it the other way around

we already have this yay


## Other Cleanup

and while you're at it. fix that food visual offset carrying bug 
and verify this comment
>             // TODO (25 / 8 / 26) must listen to table construction and deletion, can create a new event for it and update the builders // TODO and destroyers to emit those events
[cleaned this up ]

## bugs 
- the food offset when picked up and placed down. i think having the offset stored by the sprite for the food is wrong. i think the storage component should know the position
- pending reviewing of the interaction. i tnk the table should have a stroage component so it can just hold the food cleanly
- the customer leaving does not free up the interaction slot on the table which i think needs to come from the interactoin cleanup side of the code
- and the dogs sprite offsets need to be fixed for mack, and the customers

the third bug is incorrectly identifiyed. the customer does free the spot but the food entity is blocking the position. so we are on go for the table storage component amendment

## Table Food Storage
to act similarly to the counter storage. the table gains a food storage component. the waiter serving now mirrors waiter placing down. but calls the necessary order served event. 

it would be logical to extract the compoennt adjustment to some common helper that both can call, then they can differ by their events.

this would also require an extension to the food storage component so that dishes don't accidentally stack on the table and cause further issues. this is solved by establishing capacity and limits on the size of the item stack. it 
should only be a stack of one. that way. 

this would also be good for the cotuner ingeneral to establish some limit. can help with the counter picking algorithm. note this in an issue for now and return later

this should also encompass the visual draw offset fix

the storage component should have a position for the item to be rendered. on placing, we construct theitem with a positional and renderable compoennt

so there are two phases 
1. introduce the storage component into the table 
2. adjust storage component to hold the position and update the item's position. this means the head becomes an item entity with a positional and renderable, no collision
3. limit the storage.

maybe as well do issue 138 while we are at it.
i think we need to work the other way around. sort it out for counters and then come back and do it for tables

## Sub Issue 138 : Counters
### The Storage Component Overhaul
the storage compoennt needs the following
- a capcity, which should inform placement 
- and a position, which should inform where the item stored is drawn x 

- and the head should be an item entity, there's that too. it stores the stakc of items with their food id that's fine x 
- consider the component helper layer too that is how placement is actually called 


ok these layers are in place


## The interaction behaviour
- adjust the pick up and place down interaction behaviours to match this new implementation
- ok the fixi s partially there. now we need to cap the interactions performed with an interactor and interactee to one per interaction bout i suppose
- place still neesd adjusting maybe i think but we can come back to that.

mayeb not it is being desotryed, but perhaps make a note [done]
what is happening:
>the dog is picking up the food and then immediately placing it down

why
> the interaction system gathers all performable interactions and then performs them in the same frame

and then we unifrom switch to queuing instead of exectugin 

### The Hud Element and config
- simple enough, read the stack size and render it. can be a pointer to avoid explicit updating. just care for dangling pointers. that should be fine because the hud component should clean itsself up before the entity components do
- and while you're there fix up the config todo note

- before we continue we need some solution for rendering this. i think making a 
- maybe a text component ? and then its like an ascii keyed sprite sheet ?
- so we make a sprite sheet  that goes 0 - 9
- it is the test system that would manage loading, rendering, and 
- and then you can scale for font size. ok 

- so the text compoennt would store the raw string of the text that we need
- and then you read reach character, map using the config index and then you get the sprite toredner. that is quite an expensive solution thought 


i guess the easier way is to just make a text component which acts like a renderable component but it acts on a text class whose render behaviour just calls drawtextex. then you can choose font.

the text class can be simple, just stores the string 
and the text system to do the rendering

sprite just stores the texture so text can just store the text
and then renderable stores everything else so the text compoent should also store everything else and then 
pass it in

it should be strucutrally and behaviourally the same as sprite and renderable 

so you have a text component for hud elements which is then render if in the camera frame ok simple enough

lets start with that slice for now

the following is needed for text setup
- the text class with the string / char * of content 
- the hud text component, and manager containing the size the fontt, the spacing and the tint

and then to integrate it into the counter 
- we require a new hud component for the counter
- which then takes in the text element which is built currently with the text component and the positional component
- on construction is supplied by the counters item position offset and items_.size()
- then amend the take and place to adjust the hud text component. how can we align those. that can be handled by the text system 


- we need the text builder
- then the hud lifespan creator
- then the hud element builder
- then the hud element builder  is called by the entity lifespan create
- i need the hud lifespan create layer still 
## and then we go back to 123 and do it for table, sans hud element 

qol 