project( simple_tcp )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

file( GLOB SRCS *.cpp )

include_directories( ./ )
add_executable( simple_tcp ${SRCS})
target_compile_features(simple_tcp PRIVATE cxx_std_17)
