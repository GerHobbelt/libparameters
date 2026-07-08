/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_UTILS_H_
#define _LIB_PARAMS_UTILS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_classes.h>
#include <parameters/parameter_sets.h>
#include <parameters/configreader.h>
#include <parameters/reportwriter.h>
#include <parameters/CString.hpp>

#include <cstdint>
#include <string>


namespace parameters {

#include <parameters/sourceref_defstart.h>

	// --------------------------------------------------------------------------------------------------

	class SurplusParamsVector;

	// Utility functions for working with Tesseract parameters.
	class PARAMLIB_DLL_API ParamUtils {
	public:
		// Reads a file of parameter definitions and set/modify the values therein.
		// If the filename begins with a `+` or `-`, the Variables will be
		// ORed or ANDed with any current values.
		//
		// Blank lines and lines beginning # are ignored.
		//
		// Variable names are followed by one of more whitespace characters,
		// followed by the Value, which spans the rest of line.
		static bool ReadParamsFile(ConfigReader &fp, const ParamsVectorSet &set, SurplusParamsVector *surplus);

		// Set a parameter to have the given value.
		template <ParamAcceptableValueType T>
		static bool SetParam(
				const char *name, const T value,
				const ParamsVectorSet &set);
		static bool SetParam(
				const char *name, const char *value,
				const ParamsVectorSet &set);
		static bool SetParam(
				const char *name, const std::string &value,
				const ParamsVectorSet &set);

		// Set a parameter to have the given value.
		template <ParamAcceptableValueType T>
		static bool SetParam(
				const char *name, const T value,
				ParamsVector &set);
		static bool SetParam(
				const char *name, const char *value,
				ParamsVector &set);
		static bool SetParam(
				const char *name, const std::string &value,
				ParamsVector &set);

		// Produces a pointer (reference) to the parameter with the given name (of the
		// appropriate type) if it was found in any of the given vectors.
		// When `set` is empty, the `GlobalParams()` vector will be assumed
		// instead.
		//
		// Returns nullptr when param is not known.
		template <ParamDerivativeType T>
		static T *FindParam(
				const char *name,
				const ParamsVectorSet &set);
		static Param *FindParam(
				const char *name,
				const ParamsVectorSet &set,
				ParamType accepted_types_mask = ANY_TYPE_PARAM);

		// Produces a pointer (reference) to the parameter with the given name (of the
		// appropriate type) if it was found in any of the given vectors.
		// When `set` is empty, the `GlobalParams()` vector will be assumed
		// instead.
		//
		// Returns nullptr when param is not known.
		template <ParamDerivativeType T>
		static T *FindParam(
				const char *name,
				const ParamsVector &set);
		static Param *FindParam(
				const char *name,
				const ParamsVector &set,
				ParamType accepted_types_mask = ANY_TYPE_PARAM);

		// --------------------------------------------------------------------------------------------------

		struct PARAMLIB_DLL_API ReportConfigSettings {
			int                            section_level{-1};
			bool						   report_unused_params{true};
			ReportWriter::ParamInfoElement show_elements_style{ReportWriter::PARAMINFO_EXPLANATORY_STATUSREPORT_LINE};
			std::optional<std::string>     section_title{};
		};

		// Print all parameters in the given set(s) to the given output.
		static void PrintParams(ReportWriter &dst, const ParamsVectorSet &set, const ReportConfigSettings &config = {});

		// Report parameters' usage statistics, i.e. report which params have been
		// set, modified and read/checked until now during this run-time's lifetime.
		//
		// Use this method for run-time 'discovery' about which tesseract parameters
		// are actually *used* during your particular usage of the library, ergo
		// answering the question:
		// "Which of all those parameters are actually *relevant* to my use case today?"
		//
		// When `is_section_subreport` is FALSE, this will report the lump sum parameter usage
		// for the entire run. When `is_section_subreport` is TRUE, this will only report
		// the parameters that were actually used (R/W) during the last section of the
		// run, i.e. since the previous invocation of this reporting method (or when
		// it hasn't been called before: the start of the application).
		//
		// Unless `f` is stdout/stderr, this method reports via `tprintf()` as well.
		// When `f` is a valid handle, then the report is written to the given FILE,
		// which may be stdout/stderr.
		//
		// When `set` is empty, the `GlobalParams()` vector will be assumed instead.
		static void ReportParamsUsageStatistics(ReportWriter &dst, const ParamsVectorSet &set, const ReportConfigSettings &config = {});

		// --------------------------------------------------------------------------------------------------

		// Resets all parameters back to default values;
		static void ResetToDefaults(const ParamsVectorSet &set);
	};

	// template instances:
	template <>
	IntParam *ParamUtils::FindParam<IntParam>(
			const char *name,
			const ParamsVectorSet &set);
	template <>
	BoolParam *ParamUtils::FindParam<BoolParam>(
			const char *name,
			const ParamsVectorSet &set);
	template <>
	DoubleParam *ParamUtils::FindParam<DoubleParam>(
			const char *name,
			const ParamsVectorSet &set);
	template <>
	StringParam *ParamUtils::FindParam<StringParam>(
			const char *name,
			const ParamsVectorSet &set);
	template <>
	Param *ParamUtils::FindParam<Param>(
			const char *name,
			const ParamsVectorSet &set);
	template <ParamDerivativeType T>
	T *ParamUtils::FindParam(
			const char *name,
			const ParamsVector &set) {
		ParamsVectorSet pvec({const_cast<ParamsVector *>(&set)});

		return FindParam<T>(
				name,
				pvec);
	}
	template <>
	bool ParamUtils::SetParam<int32_t>(
			const char *name, const int32_t value,
			const ParamsVectorSet &set);
	template <>
	bool ParamUtils::SetParam<bool>(
			const char *name, const bool value,
			const ParamsVectorSet &set);
	template <>
	bool ParamUtils::SetParam<double>(
			const char *name, const double value,
			const ParamsVectorSet &set);
	template <ParamAcceptableValueType T>
	bool ParamUtils::SetParam(
			const char *name, const T value,
			ParamsVector &set) {
		ParamsVectorSet pvec({&set});
		return SetParam<T>(name, value, pvec);
	}

	// --------------------------------------------------------------------------------------------------

	// ready-made template instances:
	template <>
	IntParam *ParamsVectorSet::find<IntParam>(
			const char *name) const;
	template <>
	BoolParam *ParamsVectorSet::find<BoolParam>(
			const char *name) const;
	template <>
	DoubleParam *ParamsVectorSet::find<DoubleParam>(
			const char *name) const;
	template <>
	StringParam *ParamsVectorSet::find<StringParam>(
			const char *name) const;
	template <>
	Param *ParamsVectorSet::find<Param>(
			const char *name) const;

	// --------------------------------------------------------------------------------------------------

	// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

} // namespace 

#endif
