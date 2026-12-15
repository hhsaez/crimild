#ifndef CRIMILD_UNIVERSAL_SIMULATION_SIMULATION_
#define CRIMILD_UNIVERSAL_SIMULATION_SIMULATION_

#include <crimild/foundation/common/Key.hpp>
#include <crimild/math/Size2.hpp>
#include <memory>

namespace crimild::experimental {

   class Blackboard;
   class Node;
   class Camera3D;

}

namespace crimild::experimental::keys {

   // Requested at startup and updated with the actual window size in screen coordinates.
   inline constexpr Key< Size2i > WindowSize { "crimild.keys.window.size" };
   // Actual framebuffer size in pixels.
   inline constexpr Key< Size2i > PresentationSize { "crimild.keys.presentation.size" };
   inline constexpr Key< Size2i > RenderSize { "crimild.keys.render.size" };
   inline constexpr Key< std::shared_ptr< Node > > Scene { "crimild.keys.scene" };
   inline constexpr Key< std::shared_ptr< Camera3D > > Camera { "crimild.keys.camera" };

}

namespace crimild::universal::simulation {

   class Simulation {
   public:
      Simulation( void ) noexcept = default;
      virtual ~Simulation( void ) noexcept;

      Simulation( Simulation const & ) = delete;
      Simulation &operator=( Simulation const & ) = delete;

      bool setup( void ) noexcept;

      int run( std::shared_ptr< experimental::Node > const &scene, experimental::Blackboard &blackboard );

   private:
      bool m_initialized = false;
   };

}

#endif
