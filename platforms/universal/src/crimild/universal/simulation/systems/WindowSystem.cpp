#include <crimild/foundation/log/Log.hpp>
#include <crimild/universal/foundation/GLUtils.hpp>
#include <crimild/universal/simulation/systems/WindowSystem.hpp>

using namespace crimild::universal::simulation::systems;

bool WindowSystem::setup( void ) noexcept
{
   if ( m_window != nullptr ) {
      return true;
   }

   glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
   glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
   glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
   glfwWindowHint( GLFW_RESIZABLE, GLFW_TRUE );
   // macOS requires a forward-compatible context for OpenGL 3.3.
   glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE );

   m_window = glfwCreateWindow( 1280, 720, "Crimild", nullptr, nullptr );
   if ( m_window == nullptr ) {
      CRIMILD_LOG_ERROR( "Failed to create GLFW window" );
      return false;
   }

   glfwMakeContextCurrent( m_window );

#if defined( CRIMILD_PLATFORM_WIN32 ) || defined( CRIMILD_PLATFORM_LINUX )
   if ( gladLoadGL( glfwGetProcAddress ) == 0 ) {
      CRIMILD_LOG_ERROR( "Failed to initialize GLAD" );
      glfwDestroyWindow( m_window );
      m_window = nullptr;
      return false;
   }
#endif

   glfwSwapInterval( 1 );
   return true;
}

WindowSystem::~WindowSystem( void ) noexcept
{
   if ( m_window != nullptr ) {
      glfwDestroyWindow( m_window );
   }
}

bool WindowSystem::update( experimental::Blackboard & )
{
   if ( m_window == nullptr || glfwWindowShouldClose( m_window ) ) {
      return false;
   }

   glfwMakeContextCurrent( m_window );
   glClear( GL_COLOR_BUFFER_BIT );
   glfwSwapBuffers( m_window );
   return true;
}
