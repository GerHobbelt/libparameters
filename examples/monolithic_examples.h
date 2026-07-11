
#pragma once

#if defined(BUILD_MONOLITHIC)

#ifdef __cplusplus
extern "C" {
#endif

int param_activity_callback_example_main(int argc, const char **argv);
int param_casting_dispatching_example_main(int argc, const char **argv);
#if 0
int param_crossing_dll_boundary_example_main(int argc, const char **argv);
int param_colliding_names_example_main(int argc, const char **argv);
#endif
int param_display_fmt_example_main(int argc, const char **argv);
int param_display_std_format_example_main(int argc, const char **argv);
int param_dynamic_runtime_generated_example_main(int argc, const char **argv);
int param_history_dealing_with_multi_entry_points_example_main(int argc, const char **argv);
int param_history_for_batched_runs_example_main(int argc, const char **argv);
int param_history_for_experiments_and_autotuning_example_main(int argc, const char **argv);
int param_live_query_example_main(int argc, const char **argv);
int param_multiple_history_stacks_example_main(int argc, const char **argv);
int param_null_and_zero_disambiguation_example_main(int argc, const char **argv);
int param_reporting_usage_statistics_example_main(int argc, const char **argv);
int param_reset_on_each_round_example_main(int argc, const char **argv);
int param_scoped_to_container_example_main(int argc, const char **argv);
int param_scoped_with_multiple_container_instances_example_main(int argc, const char **argv);
int param_sectioned_tracking_and_reporting_example_main(int argc, const char **argv);
int param_serialize_deserialize_example_main(int argc, const char **argv);
int param_simple_example_main(int argc, const char **argv);
int param_simple_sets_example_main(int argc, const char **argv);
int param_snapshots_use_compare_report_example_main(int argc, const char **argv);
int param_unused_params_example_A_main(int argc, const char **argv);
int param_unused_params_example_B_main(int argc, const char **argv);
int param_use_with_cli11_example_main(int argc, const char **argv);
int param_use_with_getopt_example_main(int argc, const char** argv);
int param_working_with_userdef_snapshots_example_main(int argc, const char **argv);
//int parameters_test_main(int argc, const char** argv);

#ifdef __cplusplus
}
#endif

#endif
