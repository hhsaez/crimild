target_sources(
  crimild_core
  PUBLIC Blackboard.hpp
  PUBLIC Keys.hpp
  PUBLIC Resource.hpp
)

if ( CRIMILD_BUILD_TESTS )
  target_sources(
    crimild_core_test
    PRIVATE Blackboard.test.cpp
  )
endif ()

add_subdirectory( entities )
add_subdirectory( behaviors )
add_subdirectory( nodes )
add_subdirectory( systems )
