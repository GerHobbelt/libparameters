/*
 * Class definition of the history stack type: the Param value+statistics history stack is implemented as a small vector type.
 *
 * Here "small vector" is NOT meant in the way it usually is elsewhere, where "small vector" classes generally are specializations 
 * for small-size arrays that may grow dynamically.
 * *Here* we instead define a vector-style class template which has a **small footprint** and does not allocate *any* members
 * up front, i.e. the initial vector size and capacity are ZERO(0).
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#include <parameters/history_stack.h>

#include <cstdint>
#include <cstddef>
#include <type_traits>
#include <memory>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cassert>


// std::vector-like class for small size arrays with maximum capacity of 65535 slots.
// This allows us to produce a vector class instance with the smallest possible footprint.
//
// SPDX-License-Identifier: MIT
//


namespace parameters
{



} // namespace 
