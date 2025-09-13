
#pragma once

#if defined(BUILD_MONOLITHIC)

#ifdef __cplusplus
extern "C" {
#endif

int param_activity_callback_example_main(int argc, const char** argv);
int param_reporting_usage_statistics_example_main(int argc, const char** argv);
int param_scoped_to_container_example_main(int argc, const char** argv);
int param_scoped_with_multiple_container_instances_example_main(int argc, const char** argv);
int param_simple_example_main(int argc, const char** argv);
int param_simple_sets_example_main(int argc, const char** argv);
int param_unused_params_example_A_main(int argc, const char** argv);
int param_unused_params_example_B_main(int argc, const char** argv);
int param_use_with_cli11_example_main(int argc, const char** argv);
int param_use_with_getopt_example_main(int argc, const char** argv);
int parameters_test_main(int argc, const char** argv);

#ifdef __cplusplus
}
#endif

#endif
