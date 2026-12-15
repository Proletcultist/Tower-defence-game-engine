add_executable(tdg-engine)
target_link_libraries(tdg-engine
    PRIVATE
        raylib
)

target_sources(tdg-engine
    PRIVATE
        src/main.cpp
        src/game_state.cpp
        src/engine_state.cpp
        src/engine_tower_spot.cpp
        src/tower_view.cpp
        src/test_level.cpp
        src/game_hud.cpp
        src/enemy_state.cpp
        src/enemy.cpp
        src/game_control_panel.cpp
        src/game_engine.cpp
        src/tower_actions_menu_view.cpp
        src/tower_upgrade_menu.cpp
        src/player_input_controller.cpp
)

target_include_directories(tdg-engine
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
