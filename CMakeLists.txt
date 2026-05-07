cmake_minimum_required(VERSION 3.16)
project(Stripe)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -Wall -Wno-deprecated -Werror -pedantic")
add_definitions(-DSP_COMPILE_COMMAND_LINE)

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    /usr/local/include
    /opt/homebrew/Cellar/suite-sparse/7.12.2/include
    /opt/homebrew/Cellar/suite-sparse/7.12.2/include/suitesparse-cholmod
)

link_directories(
    /usr/local/lib
    /opt/homebrew/Cellar/suite-sparse/7.12.2/lib
)

set(CORE_SOURCES
    src/Complex.cpp
    src/DenseMatrix.cpp
    src/Edge.cpp
    src/Face.cpp
    src/HalfEdge.cpp
    src/LinearContext.cpp
    src/LinearEquation.cpp
    src/LinearPolynomial.cpp
    src/LinearSystem.cpp
    src/Mesh.cpp
    src/MeshIO.cpp
    src/Quaternion.cpp
    src/Real.cpp
    src/SparseMatrix.cpp
    src/Variable.cpp
    src/Vector.cpp
    src/Vertex.cpp
)

set(VIZ_SOURCES
    gui/Camera.cpp
    gui/Image.cpp
    gui/Shader.cpp
    gui/Viewer.cpp
)

set(ALL_SOURCES
    ${CORE_SOURCES}
    ${VIZ_SOURCES}
    src/main.cpp
)

add_executable(stripe ${ALL_SOURCES})

target_link_libraries(stripe
    "-framework OpenGL"
    "-framework GLUT"
    "-framework Accelerate"
    spqr
    umfpack
    cholmod
    colamd
    ccolamd
    camd
    amd
    m
    suitesparseconfig
)

install(TARGETS stripe DESTINATION bin)

add_subdirectory(apps)