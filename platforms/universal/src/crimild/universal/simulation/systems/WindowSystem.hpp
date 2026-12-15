#ifndef CRIMILD_UNIVERSAL_SIMULATION_SYSTEMS_WINDOW_
#define CRIMILD_UNIVERSAL_SIMULATION_SYSTEMS_WINDOW_

namespace crimild::experimental {

   class Blackboard;

}

// Forward declaration prevents including the full GLFW headers
struct GLFWwindow;

namespace crimild::universal::simulation::systems {

   class WindowSystem {
   public:
      WindowSystem( void ) noexcept = default;
      virtual ~WindowSystem( void ) noexcept;

      WindowSystem( WindowSystem const & ) = delete;
      WindowSystem &operator=( WindowSystem const & ) = delete;

      // Requires GLFW to be initialized by the caller.
      bool setup( void ) noexcept;

      // Presents a frame and returns true while the window is open.
      bool update( experimental::Blackboard &blackboard );

   private:
      GLFWwindow *m_window = nullptr;
   };

}

#endif
