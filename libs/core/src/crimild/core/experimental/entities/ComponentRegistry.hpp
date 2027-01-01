#ifndef CRIMILD_CORE_ENTITIES_COMPONENT_REGISTRY_
#define CRIMILD_CORE_ENTITIES_COMPONENT_REGISTRY_

#include <crimild/core/experimental/entities/ComponentStore.hpp>
#include <crimild/core/experimental/entities/Entity.hpp>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace crimild::entities {

   /**
    * The `define()` and `get()` implementations would validate that
    * a property's registered type matches the requested type.
    */
   class ComponentRegistry {
   public:
      /**
       * This registration mechanism can also include:
       * - Serialization functions.
       * - Default values.
       * - Editor metadata.
       * - Change notifications.
       * - Storage policies.
       * - Inheritance policies.
       */
      template< typename T >
      impl::ComponentStore< T > &define( std::string_view name );

      template< typename T >
      impl::ComponentStore< T > &get( std::string_view name );

      void removeAll( EntityId id )
      {
         for ( auto &[ name, store ] : m_stores ) {
            store->remove( id );
         }
      }

   private:
      std::unordered_map< std::string, std::unique_ptr< ComponentStore > > m_stores;
   };

}

#endif
