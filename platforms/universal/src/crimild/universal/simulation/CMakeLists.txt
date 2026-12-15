add_subdirectory( systems )

target_sources(
  crimild_universal

  PUBLIC Simulation.hpp
  PRIVATE Simulation.cpp
)
