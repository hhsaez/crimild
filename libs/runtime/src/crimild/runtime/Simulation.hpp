#ifndef CRIMILD_RUNTIME_SIMULATION_
#define CRIMILD_RUNTIME_SIMULATION_

#include <crimild/foundation/common/Named.hpp>
#include <crimild/foundation/common/RTTI.hpp>
#include <crimild/foundation/common/Singleton.hpp>

namespace crimild::runtime {

   class Simulation
      : public Named,
        public RTTI,
        public DynamicSingleton< Simulation > {
      CRIMILD_IMPLEMENT_RTTI( crimild::runtime::Simulation )

   public:
      static std::unique_ptr< Simulation > create( void ) noexcept;

   protected:
      Simulation( void ) noexcept;

   public:
      virtual ~Simulation( void ) noexcept;

      int run( void );
   };

}

#define CRIMILD_SIMULATE( SimulationType )                                                               \
   std::unique_ptr< crimild::runtime::Simulation > crimild::runtime::Simulation::create( void ) noexcept \
   {                                                                                                     \
      auto sim = std::make_unique< SimulationType >();                                                   \
      return sim;                                                                                        \
   }

#endif
