
#pragma once

#include <parameters/parameters.h>

extern ::parameters::BoolParam a;
extern ::parameters::Int16Param b;
extern ::parameters::IntParam c;
extern ::parameters::DoubleParam d;
extern ::parameters::StringParam e;

struct UserDefArg {
	int x;
	int y;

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

using UserDefValueParam = ::parameters::ValueTypedParam<UserDefArg, ::parameters::BasicVectorParamParseAssistant, ::parameters::CustomParamTypeId(+1)>;

extern UserDefValueParam f;

using UserDefRefParam = ::parameters::RefTypedParam<UserDefArg, ::parameters::BasicVectorParamParseAssistant, ::parameters::CustomParamTypeId(+2)>;

extern UserDefRefParam g;

