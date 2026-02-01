cmake_minimum_required(VERSION 3.20)
project(Semana_3)

set(CMAKE_CXX_STANDARD 20)

# Configuracion para encontrar OpenMP en macOS (Apple Silicon o Intel)
if(APPLE)
    if(EXISTS "/opt/homebrew/opt/libomp")
        set(OpenMP_ROOT "/opt/homebrew/opt/libomp")
    elseif(EXISTS "/usr/local/opt/libomp")
        set(OpenMP_ROOT "/usr/local/opt/libomp")
    endif()
endif()

find_package(OpenMP REQUIRED)

add_executable(Semana_3 main.cpp)
target_link_libraries(Semana_3 PUBLIC OpenMP::OpenMP_CXX)

add_executable(pruebaOMP pruebaOMP.cpp
        IMCOMPDefiniendoNHilos.cpp)
target_link_libraries(pruebaOMP PUBLIC OpenMP::OpenMP_CXX)

add_executable(RegionesParalelas RegionesParalelas.cpp)
target_link_libraries(RegionesParalelas PUBLIC OpenMP::OpenMP_CXX)

add_executable(IMCOMPDefiniendoNHilos IMCOMPDefiniendoNHilos.cpp)
target_link_libraries(IMCOMPDefiniendoNHilos PUBLIC OpenMP::OpenMP_CXX)

add_executable(SumaVectores SumaVectores.cpp
        SumaVectores.cpp)
target_link_libraries(SumaVectores PUBLIC OpenMP::OpenMP_CXX)

