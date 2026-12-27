# Issue 136 greyscale unhoverable buttons
the idea is that when a button cannot be pressed, it should visually reflect that in the same that it is indicated visually when it can be pressed.

when the button can be pressed it:
- has colour
- hovers
- and has the on click behaviour
> this is how the codebase operates currently

so it stands to reason that when the button cannot be pressed
- it has no colour
- does not hover
- and does not have the on click

YOU KNOW WHAT THIS MEANS IT MEANS WE NEED A STATE MACHINE WOOOOOOOOOOO YEAH BABY GIVE IT UP FOR STATE MACHINE
## Button State Machine 
two states, active/inactive enabled/disabled

the conditions for a button being enabled / disabled depend on the button.

right now. we only consider selling and storing

> when a dog is interacting with a station, it cannot be sold or stored. it can be sold / stored if a dog is in-flight though 

so the interaction start and cleanup fucntions will also need to trigger state changes for the buttons of the station

lets consider each state
### The state 
the state will store the on click behaviour. the on click behaviours now will default to calling the state

transition to state
transition from state 

either or can be implemented but its an xor. they just need to adjust the animation of the button to either [de/re]saturate it. same for unregistering / registering the hoverable component


## TODO summary
- button animation config setup for the new greyscale animation
- new state classes for enabled / disabled should define the click behaviour and the on transition to state functions should be defined. transition from is unecessary
- new state machine for the button with these two states. default state is enabled
- enabled -> disabled staand disabled -> enabled edges are necessary
- extend the events emitted by the interaction system and listend by the state machine system to carry the station too so the buttons can be accessed and transitioned also
- for the on_click behaviours have them call the state's click behaviour

- click payload may need to go into a type config file so both state and click system can use it

## more details for each step if needed:

actually, we dont even have to override the click behaviour, we can just ungregister and register the clickable and hoverable components and trigger the animation change. its that simple 

what's left 
- the greyscale art
- the button event wiring and the on button for the state machine transition 
- the button state machine component
- the set animation for the animation machine, although might not be completely necessary ?, if we assume the play loop but that could very easily bloat the animation systme if it just has to loop through 1 frame aniamtsion rather than just setting the naimation
- adjusting the sprite builders for the sell and store buttons to give the appropraite anim config, and only they should be given the state machine component


## bug cleanup
- not triggering on player station interaction
- i suppose the cleaner appraoch is that when an interactable takes on an interactor. it should check for hud compoentns and disable nay that it can. THAT IS THE CLEANER MORE SIMPLE APPROACH
- cook stations should only have one interaction slot and it should be from the left