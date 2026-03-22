enable_testing()

function(ds_add_test test_name)
  add_executable(${test_name} ${ARGN})
  target_link_libraries(${test_name} PRIVATE ds GTest::gtest_main)
  target_include_directories(${test_name} PRIVATE ${PROJECT_SOURCE_DIR}/include)
  gtest_discover_tests(${test_name})
endfunction()

include(GoogleTest)

ds_add_test(
  vector_test
  linear/vector_test.cpp
)

ds_add_test(
  deque_test
  linear/deque_test.cpp
)

ds_add_test(
  stack_queue_test
  adaptor/stack_queue_test.cpp
)

ds_add_test(
  heap_priority_queue_test
  adaptor/heap_priority_queue_test.cpp
)

ds_add_test(
  rb_tree_assoc_test
  tree/rb_tree_assoc_test.cpp
)

ds_add_test(
  trie_test
  string/trie_test.cpp
)

ds_add_test(
  hash_table_unordered_test
  hash/hash_table_unordered_test.cpp
)
