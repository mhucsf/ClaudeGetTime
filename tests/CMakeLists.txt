add_executable(test_time_utils
    test_time_utils.cpp
)

target_link_libraries(test_time_utils
    PRIVATE
        time_utils
        Catch2::Catch2WithMain
)

target_compile_features(test_time_utils PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(test_time_utils PRIVATE /W4)
else()
    target_compile_options(test_time_utils PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
include(Catch)
catch_discover_tests(test_time_utils)
