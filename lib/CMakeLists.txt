add_library(time_utils STATIC
    time_utils.cpp
)

target_include_directories(time_utils
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(time_utils PUBLIC cxx_std_23)

if(MSVC)
    target_compile_options(time_utils PRIVATE /W4 /WX)
else()
    target_compile_options(time_utils PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
