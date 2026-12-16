cmake_minimum_required(VERSION 3.16)
project(PigeonForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library shared by the window and the pigeon-gen CLI. It does not link
# wxWidgets, so the CLI still configures on a machine without a GUI toolkit.
add_library(pigeon_core STATIC
  src/core/FileManager.cpp
  src/core/TemplateCatalog.cpp
  src/core/ProjectGenerator.cpp
  src/core/Paths.cpp
)
target_include_directories(pigeon_core PUBLIC "${CMAKE_SOURCE_DIR}/include")
target_compile_features(pigeon_core PUBLIC cxx_std_20)

if(MSVC)
  target_compile_options(pigeon_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(pigeon_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(pigeon-gen tools/pigeon-gen.cpp)
target_link_libraries(pigeon-gen PRIVATE pigeon_core)
if(NOT MSVC)
  target_compile_options(pigeon-gen PRIVATE -Wall -Wextra -Wpedantic)
endif()

find_package(wxWidgets QUIET COMPONENTS core base)
if(wxWidgets_FOUND)
  include(${wxWidgets_USE_FILE})
  add_executable(ProjectMaker
    src/main.cpp
    src/ui/ProjectPigeonFrame.cpp
  )
  target_link_libraries(ProjectMaker PRIVATE pigeon_core ${wxWidgets_LIBRARIES})
  target_include_directories(ProjectMaker PRIVATE ${wxWidgets_INCLUDE_DIRS})
  target_compile_definitions(ProjectMaker PRIVATE ${wxWidgets_DEFINITIONS})
  if(NOT MSVC)
    target_compile_options(ProjectMaker PRIVATE -Wall -Wextra -Wpedantic)
  endif()
else()
  message(STATUS
    "wxWidgets was not found, so the ProjectMaker window will not be built. "
    "The pigeon-gen command-line tool is still available.")
endif()
