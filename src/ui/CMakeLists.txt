file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS
	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

#Add SDL3_TTF
message("Downloading SDL3_TTF... Do not stop the process, it may take a while...")
include(FetchContent)

set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL3_TTF
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.2
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SDL3_TTF)

add_library(ui STATIC ${UI_SOURCES} "UIEngine.h"
		FontManager.cpp
		FontManager.h)

target_include_directories(ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(ui PUBLIC core)
target_link_libraries(ui PUBLIC memory)
target_link_libraries(ui PUBLIC graphics)
target_link_libraries(ui PUBLIC SDL3::SDL3)
target_link_libraries(ui PUBLIC SDL3_ttf::SDL3_ttf)