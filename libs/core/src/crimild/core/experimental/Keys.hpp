#ifndef CRIMILD_CORE_EXPERIMENTAL_KEYS_
#define CRIMILD_CORE_EXPERIMENTAL_KEYS_

#include <crimild/core/Simulation/Clock.hpp>
#include <crimild/foundation/common/Key.hpp>

namespace crimild::experimental::keys {

   inline constexpr Key< crimild::Clock > Clock { "crimild.clock" };

}

#endif
