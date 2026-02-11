
#include <parameters/parameters.h>

#include "internal_helpers.hpp"
#include "logchannel_helpers.hpp"
#include "os_platform_helpers.hpp"


namespace parameters {

	// ----------------------------------------------------------------------------------

	// the global 'Param<T>::Assistant' instance provider
	static BoolSetParam::AssistantType boolvecobj_assistant{};

	template <>
	BoolSetParam::AssistantType &BoolSetParam::get_assistant() {
		return boolvecobj_assistant;
	}

	template <>
	const BoolSetParam::AssistantType &BoolSetParam::cget_assistant() {
		return boolvecobj_assistant;
	}


	// ----------------------------------------------------------------------------------

	// the global 'Param<T>::Assistant' instance provider
	static IntSetParam::AssistantType intvecobj_assistant{};

	template <>
	IntSetParam::AssistantType &IntSetParam::get_assistant() {
		return intvecobj_assistant;
	}

	template <>
	const IntSetParam::AssistantType &IntSetParam::cget_assistant() {
		return intvecobj_assistant;
	}

	// ----------------------------------------------------------------------------------

	// the global 'Param<T>::Assistant' instance provider
	static FloatSetParam::AssistantType floatvecobj_assistant{};

	template <>
	FloatSetParam::AssistantType &FloatSetParam::get_assistant() {
		return floatvecobj_assistant;
	}

	template <>
	const FloatSetParam::AssistantType &FloatSetParam::cget_assistant() {
		return floatvecobj_assistant;
	}

	// ----------------------------------------------------------------------------------

	// the global 'Param<T>::Assistant' instance provider
	static DoubleSetParam::AssistantType doublevecobj_assistant{};

	template <>
	DoubleSetParam::AssistantType &DoubleSetParam::get_assistant() {
		return doublevecobj_assistant;
	}

	template <>
	const DoubleSetParam::AssistantType &DoubleSetParam::cget_assistant() {
		return doublevecobj_assistant;
	}

	// ----------------------------------------------------------------------------------

	// the global 'Param<T>::Assistant' instance provider
	static StringSetParam::AssistantType stringvecobj_assistant{};

	template <>
	StringSetParam::AssistantType &StringSetParam::get_assistant() {
		return stringvecobj_assistant;
	}

	template <>
	const StringSetParam::AssistantType &StringSetParam::cget_assistant() {
		return stringvecobj_assistant;
	}

	// ----------------------------------------------------------------------------------

} // namespace tesseract
