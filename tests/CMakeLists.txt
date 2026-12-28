# Modified in the community Resolute/X11 edition (2026); see CHANGELOG.md.
cmake_minimum_required(VERSION 3.10)

find_package(GTest QUIET)
if (NOT GTEST_FOUND)
    message("Unable to find GTest on the system, downloading it...")
    add_subdirectory(deps/GTest)
endif()
enable_testing()

set(TESTS
        src/test_morkparser.cpp
        src/test_utils.cpp
        src/test_updates.cpp
        )

add_executable(tests src/TestResources.cpp src/TestResources.h ${TESTS})
target_include_directories(tests PRIVATE src)
target_link_libraries(tests GTest::GTest GTest::gmock GTest::gmock_main birdtray_lib)
gtest_discover_tests(tests)

add_custom_target(run_tests COMMENT "Run the Birdtray tests")
add_custom_command(TARGET run_tests
        POST_BUILD COMMAND $<TARGET_FILE:tests>)

add_executable(monitor_recovery src/test_monitor_recovery.cpp)
target_link_libraries(monitor_recovery birdtray_lib)
target_compile_definitions(monitor_recovery PRIVATE FIXTURES="${CMAKE_CURRENT_SOURCE_DIR}/res")
add_test(NAME monitor_recovery COMMAND monitor_recovery)
set_tests_properties(monitor_recovery PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 60)

if(UNIX AND NOT APPLE)
    add_executable(x11_hidden_recovery src/test_x11_hidden_recovery.cpp)
    target_link_libraries(x11_hidden_recovery birdtray_lib)
    target_link_options(x11_hidden_recovery PRIVATE
        -Wl,--wrap=_ZN8QX11Info7displayEv
        -Wl,--wrap=XGetWindowAttributes
        -Wl,--wrap=XInternAtom
        -Wl,--wrap=XGetWindowProperty)
    add_test(NAME x11_hidden_recovery COMMAND x11_hidden_recovery)
endif()
