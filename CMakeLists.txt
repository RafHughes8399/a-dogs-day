cmake_minimum_required(VERSION 3.25) # FetchContent is available in 3.11+
project(dog-days)


# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS NO)

# define compile options
set(MY_COMPILE_OPTIONS
  -Wall
  -Wextra
  #-Werror
  -pedantic-errors
  -Wconversion
  -Wcast-align
  -Wformat=2
  -Wuninitialized
  -Wnull-dereference
  -Wnon-virtual-dtor
  -Woverloaded-virtual
  -Wdeprecated-copy-dtor
  -Wold-style-cast
  -Wzero-as-null-pointer-constant
  -Wsuggest-override
  -fstack-protector-strong
  -Wshadow
  -Wimplicit-fallthrough
  -Wundef
  -Wcast-qual
  -Wconditional-uninitialized
  -Wunused-lambda-capture
  -Wloop-analysis
  -Wmove
  -Wself-assign
  -Wself-move
  -Wdangling
  -Wdelete-non-virtual-dtor
  -Wsuggest-destructor-override
  -Winconsistent-missing-destructor-override
  -Wreturn-std-move
  -Wtautological-compare
  -Wvla
  -Wduplicate-enum
  -Wextra-semi
  -Wdeprecated
  -Wsign-conversion
  -Wfloat-equal
  # Disable problematic warnings for external headers
  -Wno-double-promotion
  -Wno-missing-field-initializers
)
# setup raylib
# Dependencies
set(RAYLIB_VERSION 5.5)
find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  )
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()

# setup Catch2 (unit test framework)
# Dependencies
set(CATCH2_VERSION 3.15.1)
find_package(Catch2 3 QUIET) # QUIET or REQUIRED
if (NOT Catch2_FOUND) # If there's none, fetch and build Catch2
  include(FetchContent)
  FetchContent_Declare(
    Catch2
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/catchorg/Catch2/archive/refs/tags/v${CATCH2_VERSION}.tar.gz
  )
  FetchContent_GetProperties(Catch2)
  if (NOT catch2_POPULATED) # Have we downloaded Catch2 yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(Catch2)
  endif()
endif()

# Our Project

# add_library(lib_name src/lib_name.cpp)
# link_libraries(lib_name)

link_libraries(raylib)

add_library(raglib src/engine/raglib.cpp)
link_libraries(raglib)

add_library(debug_log_interface src/engine/logger/debug_log_interface.cpp)
link_libraries(debug_log_interface)

add_library(debug_logger src/engine/logger/debug_logger.cpp)
link_libraries(debug_logger)

add_library(events src/engine/events/events.cpp)
link_libraries(events)

add_library(queries src/engine/queries/queries.cpp)
link_libraries(queries)

add_library(item_stack src/engine/structures/item_stack.cpp)
link_libraries(item_stack)

add_library(recipe src/engine/structures/recipe.cpp)
link_libraries(recipe)


add_library(text src/rendering/text.cpp)
link_libraries(text)

add_library(factories
            src/entities/factories/dog_factory.cpp
            src/entities/factories/station_factory.cpp
            src/entities/factories/food_factory.cpp
            src/entities/factories/decoration_factory.cpp
            src/entities/factories/button_factory.cpp
            src/entities/factories/menu_factory.cpp)
link_libraries(factories)
add_library(states
  src/engine/structures/state.cpp
  src/engine/structures/state_builders.cpp
  src/engine/structures/state_machine.cpp
  src/engine/structures/state_machine_builders.cpp)
link_libraries(states)

add_library(components
  src/engine/components/component_managers.cpp
  src/engine/components/component_builders.cpp
  src/engine/components/component_helpers.cpp
  src/engine/components/entity_components/carrier_component.cpp
  src/engine/components/entity_components/food_component.cpp
  src/engine/components/entity_components/interactable_component.cpp
  src/engine/components/entity_components/interactor_component.cpp
  src/engine/components/entity_components/item_component.cpp
  src/engine/components/entity_components/key_input_component.cpp
  src/engine/components/entity_components/mouse_input_component.cpp
  src/engine/components/entity_components/movement_component.cpp
  src/engine/components/entity_components/recipes_component.cpp
  src/engine/components/entity_components/selectable_component.cpp
  src/engine/components/entity_components/food_storage_component.cpp
  src/engine/components/shared_components/collision_component.cpp
  src/engine/components/shared_components/position_component.cpp
  src/engine/components/shared_components/renderable_component.cpp
  src/engine/components/shared_components/state_machine_component.cpp
  src/engine/components/hud_components/hud_component.cpp
  src/engine/components/hud_components/clickable_component.cpp
  src/engine/components/hud_components/hoverable_component.cpp
  src/engine/components/hud_components/hidden_component.cpp
  src/engine/components/hud_components/owner_component.cpp
  src/engine/components/hud_components/inventory_storage_component.cpp
  src/engine/components/hud_components/hud_text_component.cpp)
link_libraries(components)

add_library(systems
  src/engine/systems/entity_systems/movement_system.cpp
  src/engine/systems/entity_systems/carrier_system.cpp
  src/engine/systems/shared_systems/rendering_system.cpp
  src/engine/systems/shared_systems/spatial_system.cpp
  src/engine/systems/shared_systems/collision_system.cpp
  src/engine/systems/entity_systems/interaction_system.cpp
  src/engine/systems/entity_systems/control_input_system.cpp
  src/engine/systems/entity_systems/entity_lifespan_system.cpp
  src/engine/systems/dog_systems/npc_system.cpp
  src/engine/systems/dog_systems/customer_table_system.cpp
  src/engine/systems/dog_systems/waiter_idling_system.cpp
  src/engine/systems/dog_systems/cooking_system.cpp
  src/engine/systems/entity_systems/selection_system.cpp
  src/engine/systems/shared_systems/animation_system.cpp
  src/engine/systems/shared_systems/state_machine_system.cpp
  src/engine/systems/entity_systems/food_item_system.cpp
  src/engine/systems/interface_systems/inventory_system.cpp
  src/engine/systems/interface_systems/quest_system.cpp
  src/engine/systems/interface_systems/shop_system.cpp
  src/engine/systems/entity_systems/menu_navigation_system.cpp
  src/engine/systems/hud_systems/hud.cpp
  src/engine/systems/hud_systems/click_system.cpp
  src/engine/systems/hud_systems/hud_spatial_system.cpp
  src/engine/systems/hud_systems/hover_system.cpp
  src/engine/systems/hud_systems/hud_lifespan_system.cpp
  src/engine/systems/hud_systems/text_system.cpp
  src/engine/systems/shared_systems/hud_rendering_system.cpp)
link_libraries(systems)
add_library(animation src/rendering/animation.cpp src/rendering/animation_builders.cpp)
link_libraries(animation)

add_library(sprite src/rendering/sprite.cpp src/rendering/sprite_builders.cpp)
link_libraries(sprite)


add_library(item src/engine/structures/items.cpp)
link_libraries(item)

add_library(menu src/interfaces/menus.cpp)
link_libraries(menu)

add_library(hud src/interfaces/hud.cpp)
link_libraries(hud)

add_library(store src/interfaces/shop.cpp)
link_libraries(store)

add_library(hitbox src/engine/structures/hitbox.cpp src/engine/structures/hitbox_builders.cpp)
link_libraries(hitbox)

add_library(texture src/rendering/texture.cpp)
link_libraries(texture)


add_library(entities src/entities/ecs_builders.cpp)
link_libraries(entities)
add_library(hud_builders src/hud/button_builders.cpp 
                      src/hud/page_builders.cpp 
                      src/hud/hud_builders.cpp 
                      src/hud/icon_builders.cpp
                      src/hud/text_builders.cpp)
link_libraries(hud_builders)
add_library(render_layer src/engine/structures/render_layer.cpp)
link_libraries(render_layer)

add_library(quadtree src/engine/structures/quadtree.cpp)
link_libraries(quadtree)

add_library(graph src/engine/structures/graph.cpp src/engine/structures/path.cpp)
link_libraries(graph)

add_library(game src/engine/structures/game.cpp)
link_libraries(game)

add_library(colour_replacer src/tools/colour_replacer.cpp)
add_executable(colour-replacer src/tools/colour_replacer_main.cpp)
target_link_libraries(colour-replacer colour_replacer)


add_executable(${PROJECT_NAME} src/dog_days.cpp)

target_link_libraries(${PROJECT_NAME} raylib)
set(PROJECT_TARGETS
  raglib events queries states recipe components systems animation sprite text item item_stack menu hud store hitbox texture 
  entities hud_builders factories render_layer quadtree graph debug_log_interface debug_logger game colour_replacer colour-replacer ${PROJECT_NAME}
)
foreach(target IN LISTS PROJECT_TARGETS)
  target_compile_options(${target} PRIVATE ${MY_COMPILE_OPTIONS})
  target_include_directories(${target} PRIVATE
    src
    src/rendering
    src/entities
    src/entities/factories
    src/engine
    src/engine/components
    src/engine/events
    src/engine/logger
    src/engine/queries
    src/engine/structures
    src/engine/systems
    src/hud
    src/hud/elements
    src/interfaces
    src/tools
  )
  target_include_directories(${target} SYSTEM PRIVATE ${raylib_SOURCE_DIR}/src)
endforeach()

# Tests
# Catch2 links ONLY here, never into the shipped dog-days binary.
# Catch2::Catch2WithMain provides the test runner's main().
# The game's static libs are already attached via the global link_libraries()
# calls above; here we add the test sources, headers, and the test-only macro.
add_executable(tests
  tests/smoke_test.cpp
  tests/ecs_test_game.cpp
  tests/ecs_scenarios.cpp
  tests/control_input_scenarios.cpp
  tests/spatial_scenarios.cpp
  tests/inventory_category_scenarios.cpp
  tests/inventory_item_creation_scenarios.cpp
  tests/graph_scenarios.cpp
  tests/quadtree_scenarios.cpp
  tests/customer_table_scenarios.cpp
  tests/waiter_idling_scenarios.cpp
  tests/interaction_scenarios.cpp
  tests/state_machine_scenarios.cpp
  tests/hud_scenarios.cpp
  tests/colour_replacer_scenarios.cpp
)
target_link_libraries(tests PRIVATE colour_replacer Catch2::Catch2WithMain)
# Test code needs the game's headers (and raylib), but deliberately NOT the
# strict MY_COMPILE_OPTIONS - those would fire inside Catch2 / raylib headers.
target_include_directories(tests PRIVATE
  src
  src/rendering
  src/entities
  src/entities/factories
  src/engine
  src/engine/components
  src/engine/events
  src/engine/logger
  src/engine/queries
  src/engine/structures
  src/engine/systems
  src/hud
  src/hud/elements
  src/interfaces
  src/tools
)
target_include_directories(tests SYSTEM PRIVATE ${raylib_SOURCE_DIR}/src)
# Compile the DOG_DAYS_TESTING-guarded accessors (spec step 5) into this
# target ONLY, so they never reach the shipped dog-days binary.
target_compile_definitions(tests PRIVATE DOG_DAYS_TESTING)

# Web Configurations
if (${PLATFORM} STREQUAL "Web")
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html") # Tell Emscripten to build an example.html file.
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1")
endif()

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")

    # The global link_libraries() calls above append every static lib to each
    # target's link line, so the executables list many of them more than once.
    # Apple's new linker (ld-prime) then warns "ignoring duplicate libraries".
    # The duplicates are already ignored and harmless; silence the noise. This
    # flag exists only on the new linker, which is also the one that warns.
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,-no_warn_duplicate_libraries)
    target_link_options(tests PRIVATE -Wl,-no_warn_duplicate_libraries)
endif()
