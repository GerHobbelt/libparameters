
#include "monolithic_examples.h"

// define a name for the monolith
#define USAGE_NAME   "assert_demo"

// load the monolithic definitions which you need for the dispatch table:
#include "monolithic_main_internal_defs.h"

// declare your own monolith dispatch table:
MONOLITHIC_CMD_TABLE_START()

{ "activity_callback", { .fa = param_activity_callback_example_main } },
{ "reporting_usage_statistics", { .fa = param_reporting_usage_statistics_example_main } },
{ "scoped_to_container", { .fa = param_scoped_to_container_example_main } },
{ "scoped_with_multiple_container_instances", { .fa = param_scoped_with_multiple_container_instances_example_main } },
{ "simple", { .fa = param_simple_example_main } },
{ "simple_sets", { .fa = param_simple_sets_example_main } },
{ "unused_params_B", { .fa = param_unused_params_example_A_main } },
{ "unused_params_A", { .fa = param_unused_params_example_B_main } },
{ "use_with_cli11", { .fa = param_use_with_cli11_example_main } },
{ "use_with_getopt", { .fa = param_use_with_getopt_example_main } },
{ "test", { .fa = parameters_test_main } },

MONOLITHIC_CMD_TABLE_END();

// load the monolithic core dispatcher
#include "monolithic_main_tpl.h"
