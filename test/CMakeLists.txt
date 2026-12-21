add_executable(test_list test_main.cpp test_tlist.cpp)
target_link_libraries(test_list PRIVATE linked_list GTest::gtest)

include(GoogleTest)
gtest_discover_tests(test_list)
