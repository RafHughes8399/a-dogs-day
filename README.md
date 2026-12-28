# a-dogs-day
an 2D dog-themed cafe simulator game. you control two dogs to run a cafe for dog customers. prepare and serve food to earn bones and decorate your cafe.
## state of play
### complete
- customer arrival, seating, eating and leaving
- waiter food carrying and serving
- food cooking
- decoration and station interaction and storage
- inventory management
- button hovering and clicking
### in progress [see issues]
- levelling and currency
- shop interface
- config and bug cleanup
- inventory management
### near future
- pause and start menus
- playable demo milestone of 30th of Jan 2027 
### further down the line
- dog cosmetics
- waiter tips and customer food preferences
- fully fledged animations
- save files
- tutorials
- choice of player dog

### technology framework
written in C++ using raylib as a graphics library

other components of the engine designed and developed by me. structures of note include 
- quad tree spatial partitioning for collision and interaction detection
- entity component system
- view frame render culling 
- typed interaction handling
- 9-slicing sprites
- hud component trees
- entity and hud state machines
- menu navigation trees
- debug logging
- npc behavioural systmes

### ai usage
claude has been used at times as an assistive tool to discuss designs, data strucutres, documentation and general approaches. on occasion it is used to action small, routine and repeated refactors like symbol naming, parameter and argument adjustment, file system organisation

the final code is written by hand. all art is original and handmade

### dog submissions
this game is a love letter to dogs. If you want me to add your dog to the game raise an issue in this repository using the template !
