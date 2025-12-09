
#ifdef PARAM_TEMPLATES_IMPLEMENTATION

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#define TEMPLATE_CLASS     VectorTypedParam<T, Assistant, ClassTypeId>
#define VecT(T)            std::vector<T>





	
	



	
	

	

	

	
	

	





#undef VecT
#undef TEMPLATE_PRELUDE
#undef TEMPLATE_CLASS

} // namespace tesseract

#include <parameters/sourceref_defend.h>

#endif
