
#include "monolithic_examples.h"

// define a name for the monolith
#define USAGE_NAME   "libparameters_demo"

// load the monolithic definitions which you need for the dispatch table:
#include "monolithic_main_internal_defs.h"

// declare your own monolith dispatch table:
MONOLITHIC_CMD_TABLE_START()

{ "activity_callback", { .fa = param_activity_callback_example_main } },
{ "casting_dispatching", { .fa = param_casting_dispatching_example_main } },
#if 0
{ "crossing_dll_boundary", { .fa = param_crossing_dll_boundary_example_main } },
{ "colliding_names", { .fa = param_colliding_names_example_main } },
#endif
{ "display_fmt", { .fa = param_display_fmt_example_main } },
{ "display_std_format", { .fa = param_display_std_format_example_main } },
{ "dynamic_runtime_generated", { .fa = param_dynamic_runtime_generated_example_main } },
{ "history_dealing_with_multi_entry_points", { .fa = param_history_dealing_with_multi_entry_points_example_main } },
{ "history_for_batched_runs", { .fa = param_history_for_batched_runs_example_main } },
{ "history_for_experiments_and_autotuning", { .fa = param_history_for_experiments_and_autotuning_example_main } },
{ "live_query", { .fa = param_live_query_example_main } },
{ "multiple_history_stacks", { .fa = param_multiple_history_stacks_example_main } },
{ "null_and_zero_disambiguation", { .fa = param_null_and_zero_disambiguation_example_main } },
{ "reporting_usage_statistics", { .fa = param_reporting_usage_statistics_example_main } },
{ "reset_on_each_round", { .fa = param_reset_on_each_round_example_main } },
{ "scoped_to_container", { .fa = param_scoped_to_container_example_main } },
{ "scoped_with_multiple_container_instances", { .fa = param_scoped_with_multiple_container_instances_example_main } },
{ "sectioned_tracking_and_reporting", { .fa = param_sectioned_tracking_and_reporting_example_main } },
{ "serialize_deserialize", { .fa = param_serialize_deserialize_example_main } },
{ "simple", { .fa = param_simple_example_main } },
{ "simple_sets", { .fa = param_simple_sets_example_main } },
{ "snapshots_use_compare_report", { .fa = param_snapshots_use_compare_report_example_main } },
//{ "test", { .fa = parameters_test_main } },
//{ "unused_params", { .fa = param_unused_params_example_B_main } },
{ "unused_params", { .fa = param_unused_params_example_A_main } },
{ "use_with_CLI11", { .fa = param_use_with_cli11_example_main } },
{ "use_with_getopt", { .fa = param_use_with_getopt_example_main } },
{ "working_with_userdef_snapshots", { .fa = param_working_with_userdef_snapshots_example_main } },

MONOLITHIC_CMD_TABLE_END();

// load the monolithic core dispatcher
#include "monolithic_main_tpl.h"
