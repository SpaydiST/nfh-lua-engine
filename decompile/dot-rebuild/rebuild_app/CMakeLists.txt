cmake_minimum_required(VERSION 3.16)
project(NfhRebuildUserData LANGUAGES CXX)

add_library(nfh_rebuild_userdata STATIC UserData.cpp)
target_compile_features(nfh_rebuild_userdata PUBLIC cxx_std_17)
target_include_directories(nfh_rebuild_userdata PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
set_target_properties(nfh_rebuild_userdata PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(nfh_rebuild_userdata PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(nfh_rebuild_userdata PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(nfh_rebuild_userdata_test UserData_test.cpp)
    target_link_libraries(nfh_rebuild_userdata_test PRIVATE nfh_rebuild_userdata)
    set_target_properties(nfh_rebuild_userdata_test PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(nfh_rebuild_userdata_test PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(nfh_rebuild_userdata_test PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME nfh_rebuild_userdata_test COMMAND nfh_rebuild_userdata_test)
endif()

# Explicit, standalone import. Does not run when either game binary launches.
option(NFH_ENABLE_PROFILE_IMPORT_CLI "Build the read-only Build 84 import tool" OFF)
if(NFH_ENABLE_PROFILE_IMPORT_CLI)
    find_package(ZLIB REQUIRED)
    add_executable(nfh84_import_profile
        import_build84_profile_cli.cpp
        ../rebuild_bnd/bnd.cpp
        ../rebuild_integration/campaign_catalog.cpp
        ../rebuild_loader/level_config.cpp)
    target_link_libraries(nfh84_import_profile PRIVATE nfh_rebuild_userdata ZLIB::ZLIB)
    target_compile_features(nfh84_import_profile PRIVATE cxx_std_17)
    set_target_properties(nfh84_import_profile PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(nfh84_import_profile PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(nfh84_import_profile PRIVATE -Wall -Wextra -Wpedantic -Werror)
        if(MINGW)
            target_link_options(nfh84_import_profile PRIVATE -municode)
        endif()
    endif()
endif()
