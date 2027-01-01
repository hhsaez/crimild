#ifndef CRIMILD_CORE_ENTITIES_ENTITY_REGISTRY_
#define CRIMILD_CORE_ENTITIES_ENTITY_REGISTRY_

#include <crimild/core/experimental/entities/Entity.hpp>

namespace crimild::entities {

   class EntityRegistry {
   public:
      EntityId create( void );
      void destroy( EntityId id );
      bool exists( EntityId id ) const;

   private:
      EntityId m_next = EntityId { 1 };
      std::unordered_set< EntityId > m_entities;
   };

}

#endif
