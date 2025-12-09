
//#ifdef PARAM_TEMPLATES_IMPLEMENTATION

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>		\
		requires (IsSmallInteger16<T>())

#define TEMPLATE_CLASS     SmallValueTypedParam<T, Assistant, ClassTypeId>






	

	
	
	


#undef TEMPLATE_PRELUDE
#undef TEMPLATE_CLASS     

} // namespace tesseract

#include <parameters/sourceref_defend.h>

//#endif
