#include "Simulation.hpp"

#include <SDL3/SDL.h>
#include <cmath>
#include <crimild/foundation/common/Version.hpp>
#include <crimild/foundation/log/Log.hpp>

using namespace crimild::runtime;

Simulation::Simulation( void ) noexcept
{
   CRIMILD_LOG_INFO( Version().getFullDescription() );

   const uint32_t width = 1280;
   const uint32_t height = 720;

   if ( !SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO ) ) {
      CRIMILD_LOG_FATAL( "Failed to initialize SDL" );
      return;
   }

   m_window = SDL_CreateWindow(
      getName().c_str(),
      width,
      height,
      SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
   );
   if ( !m_window ) {
      CRIMILD_LOG_ERROR( "Failed to create SDL window" );
      return;
   }

   m_renderer = SDL_CreateRenderer( m_window, NULL );
   if ( !m_renderer ) {
      CRIMILD_LOG_ERROR( "Failed to create SDL renderer" );
      return;
   }

   SDL_ShowWindow( m_window );
   {
      int w, h, bbw, bbh;
      SDL_GetWindowSize( m_window, &w, &h );
      SDL_GetWindowSizeInPixels( m_window, &bbw, &bbh );
      CRIMILD_LOG_INFO( "Window Size: ", w, "x", h );
      CRIMILD_LOG_INFO( "Backbuffer size: ", bbw, "x", bbh );
      if ( w != bbw ) {
         CRIMILD_LOG_INFO( "Using HDPI" );
      }
   }

   SDL_SetRenderVSync( m_renderer, -1 ); // enable vsync

   CRIMILD_LOG_INFO( "Simulation started" );

   m_running = true;
}

Simulation::~Simulation( void ) noexcept
{
   m_running = false;

   if ( m_renderer ) {
      SDL_DestroyRenderer( m_renderer );
      m_renderer = nullptr;
   }

   if ( m_window ) {
      SDL_DestroyWindow( m_window );
      m_window = nullptr;
   }

   SDL_Quit();

   CRIMILD_LOG_INFO( "Simulation terminated" );
}

void Simulation::setup( void )
{
   // TODO
}

bool Simulation::update( void )
{
   return true;
}

void Simulation::render( void )
{
   auto time = SDL_GetTicks() / 1000.0f;
   auto red = ( std::sin( time ) + 1 ) / 2.0 * 255;
   auto green = ( std::sin( time / 2 ) + 1 ) / 2.0 * 255;
   auto blue = ( std::sin( time ) * 2 + 1 ) / 2.0 * 255;

   SDL_SetRenderDrawColor( m_renderer, red, green, blue, SDL_ALPHA_OPAQUE );
   SDL_RenderClear( m_renderer );

   SDL_RenderPresent( m_renderer );
}
