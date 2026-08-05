
#pragma once

#include <parameters/parameters.h>

#ifndef SINGLE_SOURCE_DEMO 

extern ::parameters::BoolParam a;
extern ::parameters::Int16Param b;
extern ::parameters::IntParam c;
extern ::parameters::DoubleParam d;
extern ::parameters::StringParam e;

#endif

struct UserDefArg {
	short int x;
	short int y;

	// fix error C2676: binary '!=': 'T' does not define this operator or a conversion to a type acceptable to the predefined operator
	constexpr bool operator ==(struct UserDefArg v2) const noexcept {
		return x == v2.x && y == v2.y;
	}

	constexpr bool empty() const noexcept {
		return false;
	}

	std::string to_string() const noexcept {
		return std::format("(x:{}, y:{})", x, y);
	}
};

#if 0
// error thanks to concepts/constraints checks in the template:
using UserDefValueParam = ::parameters::ValueTypedParam<UserDefArg, ::parameters::BasicVectorParamParseAssistant, ::parameters::CustomParamTypeId(+1)>;
#else
using UserDefValueParam = ::parameters::RefTypedParam<UserDefArg, ::parameters::BasicVectorParamParseAssistant, ::parameters::CustomParamTypeId(+1)>;
#endif

using UserDefRefParam = ::parameters::RefTypedParam<UserDefArg, ::parameters::BasicVectorParamParseAssistant, ::parameters::CustomParamTypeId(+2)>;

#ifndef SINGLE_SOURCE_DEMO 

extern UserDefValueParam f;

extern UserDefRefParam g;

#endif

