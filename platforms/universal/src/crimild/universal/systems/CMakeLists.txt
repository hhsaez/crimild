crimild_trace()

target_sources(
  crimild_universal

  PRIVATE DebugSystem.cpp
  PUBLIC DebugSystem.hpp
  PRIVATE GLFWInputSystem.cpp
  PRIVATE GLFWInputSystem.hpp
  PRIVATE GLFWSystem.cpp
  PUBLIC GLFWSystem.hpp
  PRIVATE GLFWWindow.cpp
  PUBLIC GLFWWindow.hpp
  PRIVATE PhysicsSystem.cpp
  PRIVATE PhysicsSystem.hpp
  PRIVATE RenderSystem.cpp
  PRIVATE RenderSystem.hpp
  PRIVATE SimulationSystem.hpp
  PRIVATE UniversalSceneRunner.cpp
  PUBLIC UniversalSceneRunner.hpp
)
