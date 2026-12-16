add_subdirectory( foundation )
add_subdirectory( math )
add_subdirectory( coding )
add_subdirectory( core )

if ( CRIMILD_BUILD_RUNTIME )
  add_subdirectory( runtime )
endif ()
