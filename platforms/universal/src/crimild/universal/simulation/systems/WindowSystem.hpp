#ifndef CRIMILD_UNIVERSAL_SIMULATION_SYSTEMS_WINDOW_
#define CRIMILD_UNIVERSAL_SIMULATION_SYSTEMS_WINDOW_

#include <crimild/core/Common/Signal.hpp>
#include <crimild/math/Size2.hpp>
#include <optional>

namespace crimild::experimental {

   class Blackboard;

}

// Forward declaration prevents including the full GLFW headers
struct GLFWwindow;

namespace crimild::universal::simulation::systems {

   class WindowSystem {
   public:
      struct KeyInfo {
         int key;
         int scancode;
         int mod;
      };

      Signal< KeyInfo > onKeyPressed;
      Signal< KeyInfo > onKeyReleased;
      Signal< KeyInfo > onKeyRepeated;
      Signal< int, double, double > onMouseButtonPressed;
      Signal< int, double, double > onMouseButtonReleased;

      WindowSystem( void ) noexcept = default;
      virtual ~WindowSystem( void ) noexcept;

      WindowSystem( WindowSystem const & ) = delete;
      WindowSystem &operator=( WindowSystem const & ) = delete;

      // Requires GLFW to be initialized by the caller.
      bool setup( std::optional< Size2i > requestedSize = std::nullopt ) noexcept;

      // Publishes the actual window and framebuffer sizes and presents a frame while open.
      bool update( experimental::Blackboard &blackboard );

   private:
      GLFWwindow *m_window = nullptr;
   };

}

#endif
