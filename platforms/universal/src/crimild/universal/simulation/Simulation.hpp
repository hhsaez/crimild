#ifndef CRIMILD_UNIVERSAL_SIMULATION_SIMULATION_
#define CRIMILD_UNIVERSAL_SIMULATION_SIMULATION_

namespace crimild::universal::simulation {

   class Simulation {
   public:
      Simulation( int argc, char **argv ) noexcept;
      virtual ~Simulation( void ) noexcept;

      int run( void );

   private:
      bool m_initialized = false;
   };

}

#endif
