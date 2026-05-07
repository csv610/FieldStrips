cmake_minimum_required(VERSION 3.16)

set(CORE_SOURCES
    ${CMAKE_SOURCE_DIR}/src/Complex.cpp
    ${CMAKE_SOURCE_DIR}/src/DenseMatrix.cpp
    ${CMAKE_SOURCE_DIR}/src/Edge.cpp
    ${CMAKE_SOURCE_DIR}/src/Face.cpp
    ${CMAKE_SOURCE_DIR}/src/HalfEdge.cpp
    ${CMAKE_SOURCE_DIR}/src/LinearContext.cpp
    ${CMAKE_SOURCE_DIR}/src/LinearEquation.cpp
    ${CMAKE_SOURCE_DIR}/src/LinearPolynomial.cpp
    ${CMAKE_SOURCE_DIR}/src/LinearSystem.cpp
    ${CMAKE_SOURCE_DIR}/src/Mesh.cpp
    ${CMAKE_SOURCE_DIR}/src/MeshIO.cpp
    ${CMAKE_SOURCE_DIR}/src/Quaternion.cpp
    ${CMAKE_SOURCE_DIR}/src/Real.cpp
    ${CMAKE_SOURCE_DIR}/src/SparseMatrix.cpp
    ${CMAKE_SOURCE_DIR}/src/Variable.cpp
    ${CMAKE_SOURCE_DIR}/src/Vector.cpp
    ${CMAKE_SOURCE_DIR}/src/Vertex.cpp
)

set(APP_LIBS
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

add_executable(compute-field
    compute-field.cpp
    ${CORE_SOURCES}
)
target_link_libraries(compute-field ${APP_LIBS})

add_executable(analyze-singularities
    analyze-singularities.cpp
    ${CORE_SOURCES}
)
target_link_libraries(analyze-singularities ${APP_LIBS})

add_executable(compute-parameterization
    compute-parameterization.cpp
    ${CORE_SOURCES}
)
target_link_libraries(compute-parameterization ${APP_LIBS})

add_executable(align-curvature
    align-curvature.cpp
    ${CORE_SOURCES}
)
target_link_libraries(align-curvature ${APP_LIBS})

add_executable(export-field
    export-field.cpp
    ${CORE_SOURCES}
)
target_link_libraries(export-field ${APP_LIBS})

install(TARGETS
    compute-field
    analyze-singularities
    compute-parameterization
    align-curvature
    export-field
    DESTINATION bin
)