#include "Simulation.hpp"

#include <crimild/foundation/log/Log.hpp>

#define SDL_MAIN_USE_CALLBACKS // This is necessary for the new callbacks API. To use the legacy API, don't define this.
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_main.h>

std::shared_ptr< crimild::runtime::Simulation > simulation;

SDL_AppResult SDL_Fail()
{
   CRIMILD_LOG_ERROR( "SDL Error ", SDL_GetError() );
   return SDL_APP_FAILURE;
}

SDL_AppResult SDL_AppInit( void **appstate, int argc, char *argv[] )
{
   simulation = crimild::runtime::Simulation::create();
   if ( !simulation->isRunning() ) {
      return SDL_Fail();
   }

   simulation->setup();

   return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent( void *appstate, SDL_Event *event )
{
   if ( event->type == SDL_EVENT_QUIT ) {
      simulation->terminate();
   }

   return simulation->isRunning() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
}

SDL_AppResult SDL_AppIterate( void *appstate )
{
   if ( auto sim = simulation ) {
      if ( !sim->update() ) {
         return SDL_APP_SUCCESS;
      }
      sim->render();
   }
   return SDL_APP_CONTINUE;
}

void SDL_AppQuit( void *appstate, SDL_AppResult result )
{
   simulation = nullptr;
}
