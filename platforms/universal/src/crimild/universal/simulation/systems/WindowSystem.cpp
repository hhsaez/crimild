#include <crimild/core/experimental/Blackboard.hpp>
#include <crimild/foundation/log/Log.hpp>
#include <crimild/universal/foundation/GLUtils.hpp>
#include <crimild/universal/simulation/Simulation.hpp>
#include <crimild/universal/simulation/systems/WindowSystem.hpp>

using namespace crimild::universal::simulation::systems;

bool WindowSystem::setup( std::optional< Size2i > requestedSize ) noexcept
{
   if ( m_window != nullptr ) {
      return true;
   }

   const auto size = requestedSize.value_or( Size2i { 1280, 720 } );
   if ( size.width <= 0 || size.height <= 0 ) {
      CRIMILD_LOG_ERROR( "Invalid window size (", size.width, "x", size.height, ")" );
      return false;
   }

   glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
   glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
   glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
   glfwWindowHint( GLFW_RESIZABLE, GLFW_TRUE );
   // macOS requires a forward-compatible context for OpenGL 3.3.
   glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE );

   m_window = glfwCreateWindow( size.width, size.height, "Crimild", nullptr, nullptr );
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

   glfwSetWindowUserPointer( m_window, this );
   glfwSetKeyCallback(
      m_window,
      []( GLFWwindow *window, int key, int scancode, int action, int mods ) {
         auto self = static_cast< WindowSystem * >( glfwGetWindowUserPointer( window ) );
         if ( self == nullptr ) {
            return;
         }

         const KeyInfo info { .key = key, .scancode = scancode, .mod = mods };
         if ( action == GLFW_PRESS ) {
            self->onKeyPressed( info );
         } else if ( action == GLFW_RELEASE ) {
            self->onKeyReleased( info );
         } else if ( action == GLFW_REPEAT ) {
            self->onKeyRepeated( info );
         }
      }
   );

   glfwSetMouseButtonCallback(
      m_window,
      []( GLFWwindow *window, int button, int action, int ) {
         auto self = static_cast< WindowSystem * >( glfwGetWindowUserPointer( window ) );
         if ( self == nullptr ) {
            return;
         }

         double x, y;
         glfwGetCursorPos( window, &x, &y );
         if ( action == GLFW_PRESS ) {
            self->onMouseButtonPressed( button, x, y );
         } else if ( action == GLFW_RELEASE ) {
            self->onMouseButtonReleased( button, x, y );
         }
      }
   );

   glfwSwapInterval( 1 );
   return true;
}

WindowSystem::~WindowSystem( void ) noexcept
{
   if ( m_window != nullptr ) {
      glfwDestroyWindow( m_window );
   }
}

bool WindowSystem::update( experimental::Blackboard &blackboard )
{
   if ( m_window == nullptr || glfwWindowShouldClose( m_window ) ) {
      return false;
   }

   glfwMakeContextCurrent( m_window );

   Size2i windowSize {};
   glfwGetWindowSize( m_window, &windowSize.width, &windowSize.height );
   blackboard.set( experimental::keys::WindowSize, windowSize );

   Size2i presentationSize {};
   glfwGetFramebufferSize( m_window, &presentationSize.width, &presentationSize.height );
   blackboard.set( experimental::keys::PresentationSize, presentationSize );

   glClear( GL_COLOR_BUFFER_BIT );
   glfwSwapBuffers( m_window );
   return true;
}
