cmake_minimum_required(VERSION 3.16)
project(Snake LANGUAGES CXX)

# Utiliser le standard C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Rechercher SFML 2 (composants graphics, window, system, audio)
find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

# Récupérer tous les fichiers .cpp dans le dossier src/
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

# Créer l'exécutable nommé "snake"
add_executable(snake ${SOURCES})

# Lier les bibliothèques SFML à l'exécutable
target_link_libraries(snake PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)
