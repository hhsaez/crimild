#include <crimild/core/experimental/Blackboard.hpp>
#include <crimild/foundation/log/Log.hpp>
#include <crimild/universal/foundation/GLUtils.hpp>
#include <crimild/universal/simulation/Simulation.hpp>
#include <crimild/universal/simulation/systems/WindowSystem.hpp>

using namespace crimild::experimental;
using namespace crimild::universal::simulation;

bool Simulation::setup( void ) noexcept
{
   if ( m_initialized ) {
      return true;
   }

   CRIMILD_LOG_INFO( "Initializing GLFW System" );

   glfwSetErrorCallback(
      []( int error, const char *description ) {
         CRIMILD_LOG_ERROR( "GLFW Error (", error, "): ", description );
      }
   );

   if ( !glfwInit() ) {
      CRIMILD_LOG_ERROR( "Cannot initialize GLFW System" );
      return false;
   }

   m_initialized = true;
   return true;
}

Simulation::~Simulation( void ) noexcept
{
   if ( m_initialized ) {
      CRIMILD_LOG_INFO( "Destroying GLFW System" );
      glfwTerminate();
   }
}

int Simulation::run( std::shared_ptr< Node > const &, Blackboard &blackboard )
{
   if ( !setup() ) {
      return -1;
   }

   systems::WindowSystem window;
   if ( !window.setup( blackboard.get( keys::WindowSize ) ) ) {
      return -1;
   }

   while ( window.update( blackboard ) ) {
      glfwPollEvents();
   }

   return 0;
}
