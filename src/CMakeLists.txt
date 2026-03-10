add_executable(get_time
    main.cpp
)

target_link_libraries(get_time
    PRIVATE
        time_utils
)

target_compile_features(get_time PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(get_time PRIVATE /W4 /WX)
else()
    target_compile_options(get_time PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

install(TARGETS get_time
    RUNTIME DESTINATION bin
)
