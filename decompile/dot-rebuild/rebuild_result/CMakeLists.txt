cmake_minimum_required(VERSION 3.16)
project(NfhRebuildWorldResult LANGUAGES CXX)

include(CTest)
if(NOT TARGET nfh_rebuild_userdata)
    add_subdirectory(../rebuild_app userdata)
endif()
add_library(nfh_rebuild_world_result STATIC world_result.cpp)
target_link_libraries(nfh_rebuild_world_result PUBLIC nfh_rebuild_userdata)
target_include_directories(nfh_rebuild_world_result PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
set_target_properties(nfh_rebuild_world_result PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)

add_library(nfh_rebuild_reaction_scorer STATIC reaction_scorer.cpp ../rebuild_loader/level_config.cpp)
target_link_libraries(nfh_rebuild_reaction_scorer PUBLIC nfh_rebuild_world_result)
set_target_properties(nfh_rebuild_reaction_scorer PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)

if(BUILD_TESTING)
    add_executable(nfh_rebuild_world_result_test world_result_test.cpp)
    target_link_libraries(nfh_rebuild_world_result_test PRIVATE nfh_rebuild_world_result)
    set_target_properties(nfh_rebuild_world_result_test PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    add_test(NAME nfh_rebuild_world_result_test COMMAND nfh_rebuild_world_result_test)
    add_executable(nfh_rebuild_reaction_scorer_test reaction_scorer_test.cpp)
    target_link_libraries(nfh_rebuild_reaction_scorer_test PRIVATE nfh_rebuild_reaction_scorer)
    set_target_properties(nfh_rebuild_reaction_scorer_test PROPERTIES
        CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    add_test(NAME nfh_rebuild_reaction_scorer_test COMMAND nfh_rebuild_reaction_scorer_test)
endif()
# The proprietary fixture is supplied locally, never copied into the test tree.
set(NFH84_REAL_CAMPAIGN_ARCHIVE "" CACHE FILEPATH "Optional local Build 84 Showcase gamedata.bnd")
if(BUILD_TESTING AND NFH84_REAL_CAMPAIGN_ARCHIVE)
    find_package(ZLIB REQUIRED)
    add_executable(nfh_rebuild_real_campaign_result_test
        world_result_real_campaign_test.cpp
        ../rebuild_bnd/bnd.cpp
        ../rebuild_integration/campaign_catalog.cpp)
    target_link_libraries(nfh_rebuild_real_campaign_result_test PRIVATE nfh_rebuild_reaction_scorer ZLIB::ZLIB)
    set_target_properties(nfh_rebuild_real_campaign_result_test PROPERTIES
        CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    add_test(NAME nfh_rebuild_real_campaign_result_test COMMAND
        nfh_rebuild_real_campaign_result_test "${NFH84_REAL_CAMPAIGN_ARCHIVE}")
endif()

if(BUILD_TESTING AND NFH84_REAL_CAMPAIGN_ARCHIVE)
    add_executable(nfh_rebuild_showcase_campaign_test
        showcase_campaign_test.cpp showcase_campaign.cpp
        ../rebuild_bnd/bnd.cpp
        ../rebuild_integration/campaign_catalog.cpp)
    target_link_libraries(nfh_rebuild_showcase_campaign_test PRIVATE nfh_rebuild_reaction_scorer ZLIB::ZLIB)
    set_target_properties(nfh_rebuild_showcase_campaign_test PROPERTIES
        CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    add_test(NAME nfh_rebuild_showcase_campaign_test COMMAND
        nfh_rebuild_showcase_campaign_test "${NFH84_REAL_CAMPAIGN_ARCHIVE}")
endif()
