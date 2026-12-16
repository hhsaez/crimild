crimild_trace()

if ((APPLE AND NOT CMAKE_SYSTEM_NAME MATCHES "Darwin") OR EMSCRIPTEN)
  # Disable shared builds on platforms where it does not make sense to use them
  set(BUILD_SHARED_LIBS OFF CACHE INTERNAL "")    
  set(SDL_SHARED OFF)
else()
  set(SDL_SHARED ON)
endif()

if(MSVC)
  if(NOT CMAKE_GENERATOR STREQUAL "Ninja")
    # parallelize each target, unless Ninja is the generator
    add_compile_options(/MP)
  endif()
endif()

add_library( crimild_runtime STATIC )

add_subdirectory( src )

# Configure SDL by calling its CMake file.
# we use EXCLUDE_FROM_ALL so that its install targets and configs don't
# pollute upwards into our configuration.
add_subdirectory(
  ${Crimild_SOURCE_DIR}/third-party/SDL
  SDL_build
  EXCLUDE_FROM_ALL
) 

set(SDLTTF_VENDORED ON) # tell SDL_ttf to build its own dependencies
add_subdirectory(
  ${Crimild_SOURCE_DIR}/third-party/SDL_ttf
  SDL_ttf-build
  EXCLUDE_FROM_ALL
)

# disable formats we don't use to make the build faster and smaller.
# Also some of these don't work on all platforms so you'll need to do some experimentation.
set(SDLMIXER_MIDI_NATIVE OFF)     
set(SDLMIXER_GME OFF)
set(SDLMIXER_WAVPACK OFF)     
set(SDLMIXER_MOD OFF)
set(SDLMIXER_MOD_XMP OFF)
set(SDLMIXER_OPUS OFF)
set(SDLMIXER_MP3_MPG123 OFF)
set(SDLMIXER_VORBIS_VORBISFILE OFF)
set(SDLMIXER_FLAC_LIBFLAC OFF)
set(SDLMIXER_VENDORED ON)   # tell SDL_mixer to build its own dependencies
add_subdirectory(
  ${Crimild_SOURCE_DIR}/third-party/SDL_mixer
  SDL_mixer-build
  EXCLUDE_FROM_ALL
)

# disable formats we don't use to make the build faster and smaller.
set(SDLIMAGE_AVIF OFF)	
set(SDLIMAGE_BMP OFF)
set(SDLIMAGE_JPG OFF)
set(SDLIMAGE_WEBP OFF)
# SDL3 includes built-in support for loading PNGs.
# If you need more than what that supports, enable this option.
set(SDLIMAGE_PNG_LIBPNG OFF)   
set(SDLIMAGE_VENDORED ON)
add_subdirectory(
  ${Crimild_SOURCE_DIR}/third-party/SDL_image
  SDL_image-build
  EXCLUDE_FROM_ALL
)

target_include_directories(
  crimild_runtime
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)

target_compile_features( crimild_runtime PUBLIC cxx_std_20 )

target_link_libraries(
  crimild_runtime

  PRIVATE crimild::foundation
  PRIVATE crimild::math
  PRIVATE crimild::coding
  PRIVATE crimild::core

  PRIVATE SDL3_ttf::SDL3_ttf
	PRIVATE SDL3_mixer::SDL3_mixer
	PRIVATE SDL3_image::SDL3_image
  PRIVATE SDL3::SDL3
)

add_library( crimild::runtime ALIAS crimild_runtime )

# on Web targets, we need CMake to generate a HTML webpage. 
if ( EMSCRIPTEN )
	set ( CMAKE_EXECUTABLE_SUFFIX ".html" CACHE INTERNAL "" )
endif()
