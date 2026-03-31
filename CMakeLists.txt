cmake_minimum_required(VERSION 3.15)
project(PureCppVision CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenCV REQUIRED)

find_package(NumCpp REQUIRED)

find_package(Matplot++ REQUIRED)

add_executable(main WIN32 
	pch.hpp
	main.cpp 
	App.hpp 
	App.cpp
)

target_link_libraries(main PRIVATE
    ${OpenCV_LIBS}
    NumCpp::NumCpp
    Matplot++::matplot

)

if(WIN32)
    foreach(OpenCV_DLL ${OpenCV_LIBS})
        if(TARGET ${OpenCV_DLL})
            add_custom_command(TARGET main POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:${OpenCV_DLL}>
                $<TARGET_FILE_DIR:main>
            )
        endif()
    endforeach()
endif()
target_precompile_headers(main PRIVATE pch.hpp)