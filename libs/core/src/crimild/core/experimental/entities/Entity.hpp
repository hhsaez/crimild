#ifndef CRIMILD_CORE_ENTITIES_ENTITY_
#define CRIMILD_CORE_ENTITIES_ENTITY_

#include <cstddef>
#include <limits>

namespace crimild::entities {

   /**
    * \todo We should consider introducing generational handlers in later
    * iterations to allow recycling EntityIds safely.
    */
   enum class EntityId : size_t { };

   constexpr EntityId Null = EntityId { std::numeric_limits< size_t >::max() };

}

#endif
