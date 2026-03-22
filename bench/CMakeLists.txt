add_executable(ds_bench benchmark_containers.cpp)
target_link_libraries(ds_bench PRIVATE ds)
target_include_directories(ds_bench PRIVATE ${PROJECT_SOURCE_DIR}/include)
