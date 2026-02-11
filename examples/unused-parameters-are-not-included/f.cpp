
// var f

#include <parameters/parameters.h>

#include "var-a-b-c-d.hpp"

using namespace parameters;

// declare a parameter instance (variable) and hook it up to the global set:
UserDefValueParam f({.x = 3, .y = 7}, "f", "example variable `f`");


// ------------- UserDefValueParam type-related methods ------------------------------------

static UserDefValueParam::TheEventHandlers udef_class_handlers{
	// TODO
	//.on_modify_f 
	//.on_parse_f 
	//.on_format_f 
};

template<>
const UserDefValueParam::TheEventHandlers UserDefValueParam::getTheDefaultEventHandlers() {
	return udef_class_handlers;
}
