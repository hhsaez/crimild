#ifndef CRIMILD_RUNTIME_SIMULATION_
#define CRIMILD_RUNTIME_SIMULATION_

#include <crimild/foundation/common/Named.hpp>
#include <crimild/foundation/common/RTTI.hpp>
#include <crimild/foundation/common/Singleton.hpp>
#include <memory>

// Forward declartions to avoid including SDL headers
struct SDL_Window;
struct SDL_Renderer;

namespace crimild::runtime {

   class Simulation
      : public Named,
        public RTTI,
        public DynamicSingleton< Simulation > {
      CRIMILD_IMPLEMENT_RTTI( crimild::runtime::Simulation )

   public:
      static std::shared_ptr< Simulation > create( void ) noexcept;

   protected:
      Simulation( void ) noexcept;

   public:
      virtual ~Simulation( void ) noexcept;

      inline bool isRunning( void ) const { return m_running; }

      virtual void setup( void );

      virtual bool update( void );

      virtual void render( void );

      inline void terminate( void ) { m_running = false; }

   private:
      bool m_running = true;

      SDL_Window *m_window = nullptr;
      SDL_Renderer *m_renderer = nullptr;
   };

}

#define CRIMILD_SIMULATE( SimulationType )                                                               \
   std::shared_ptr< crimild::runtime::Simulation > crimild::runtime::Simulation::create( void ) noexcept \
   {                                                                                                     \
      return std::make_shared< SimulationType >();                                                       \
   }

#endif
