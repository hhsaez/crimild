#ifndef CRIMILD_CORE_ENTITIES_COMPONENT_
#define CRIMILD_CORE_ENTITIES_COMPONENT_

#include <crimild/core/experimental/entities/Entity.hpp>
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace crimild::entities {

   class ComponentStore {
   public:
      virtual ~ComponentStore( void ) = default;

      virtual bool contains( EntityId id ) const;

      virtual void remove( EntityId id );
   };

   namespace impl {

      template< typename T >
      class ComponentStore : public crimild::entities::ComponentStore {
      public:
         void set( EntityId id, T value );

         T *get( EntityId id );
         const T *get( EntityId id ) const;

         virtual bool contains( EntityId id ) const override;
         virtual void remove( EntityId id ) override;

         auto begin( void ) { return std::begin( m_data ); }
         auto end( void ) { return std::end( m_data ); }

      private:
         std::unordered_map< EntityId, T > m_data;
      };

      template< typename T >
      class SparseComponentStore : public crimild::entities::ComponentStore {
      public:
         void set( EntityId id, T value );

         T *get( EntityId id );
         const T *get( EntityId id ) const;

         virtual bool contains( EntityId id ) const override;
         virtual void remove( EntityId id ) override;

         auto begin( void ) { return std::begin( m_sparse ); }
         auto end( void ) { return std::end( m_sparse ); }

      private:
         // A sparse-set provides fast lookup with densely packed data.
         std::vector< size_t > m_sparse;
         std::vector< EntityId > m_entities;
         std::vector< T > m_values;
      };

   }

}

#endif
