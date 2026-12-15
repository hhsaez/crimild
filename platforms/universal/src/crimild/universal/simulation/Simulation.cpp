#include <crimild/foundation/log/Log.hpp>
#include <crimild/universal/foundation/GLUtils.hpp>
#include <crimild/universal/simulation/Simulation.hpp>

using namespace crimild::universal::simulation;

Simulation::Simulation( int argc, char **argv ) noexcept
{
   CRIMILD_LOG_INFO( "Initializing GLFW System" );

   glfwSetErrorCallback(
      []( int error, const char *description ) {
         CRIMILD_LOG_ERROR( "GLFW Error (", error, "): ", description );
      }
   );

   m_initialized = false;

   if ( !glfwInit() ) {
      CRIMILD_LOG_FATAL( "Cannot initialize GLFW System" );
      return;
   }

   m_initialized = true;
}

Simulation::~Simulation( void ) noexcept
{
   if ( m_initialized ) {
      CRIMILD_LOG_INFO( "Destroying GLFW System" );
      glfwTerminate();
   }
}

int Simulation::run( void )
{
   if ( !m_initialized ) {
      return -1;
   }

   return 0;
}
