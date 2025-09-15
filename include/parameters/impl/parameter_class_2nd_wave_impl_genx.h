/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#if defined(TEMPLATE_CLASS) && defined(TEMPLATE_PRELUDE) && defined(PARAM_TEMPLATES_IMPLEMENTATION) && 0

namespace parameters {

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			TEMPLATE_CLASS *source = source_vec->find<TEMPLATE_CLASS>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(T(b_default_), PARAM_VALUE_IS_RESET, nullptr);
	}

} // namespace tesseract

#endif
