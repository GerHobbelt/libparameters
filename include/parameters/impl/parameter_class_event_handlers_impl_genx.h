
#if defined(TEMPLATE_CLASS) && defined(TEMPLATE_PRELUDE) && defined(PARAM_TEMPLATES_IMPLEMENTATION)

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::ParamOnModifyFunction* TEMPLATE_CLASS::set_on_modify_handler(TEMPLATE_CLASS::ParamOnModifyFunction* on_modify_f) {
		TEMPLATE_CLASS::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = getTheDefaultEventHandlers().on_modify_f;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::clear_on_modify_handler() {
		event_.on_modify_f = getTheDefaultEventHandlers().on_modify_f;
	}
	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::ParamOnValidateFunction* TEMPLATE_CLASS::set_on_validate_handler(TEMPLATE_CLASS::ParamOnValidateFunction* on_validate_f) {
		TEMPLATE_CLASS::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = getTheDefaultEventHandlers().on_validate_f;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::clear_on_validate_handler() {
		event_.on_validate_f = getTheDefaultEventHandlers().on_validate_f;
	}
	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::ParamOnParseFunction* TEMPLATE_CLASS::set_on_parse_handler(TEMPLATE_CLASS::ParamOnParseFunction* on_parse_f) {
		TEMPLATE_CLASS::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = getTheDefaultEventHandlers().on_parse_f;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::clear_on_parse_handler() {
		event_.on_parse_f = getTheDefaultEventHandlers().on_parse_f;
	}
	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::ParamOnFormatFunction* TEMPLATE_CLASS::set_on_format_handler(TEMPLATE_CLASS::ParamOnFormatFunction* on_format_f) {
		TEMPLATE_CLASS::ParamOnFormatFunction* rv = event_.on_format_f;
		if (!on_format_f)
			on_format_f = getTheDefaultEventHandlers().on_format_f;
		event_.on_format_f = on_format_f;
		return rv;
	}
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::clear_on_format_handler() {
		event_.on_format_f = getTheDefaultEventHandlers().on_format_f;
	}

#endif
