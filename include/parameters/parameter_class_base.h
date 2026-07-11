/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_BASE_H_
#define _LIB_PARAMS_CLASSES_BASE_H_

#include <parameters/dll_export_helper.h>
#include <parameters/impl/internal_dev_diagnostics.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_globals.h>
#include <parameters/parameter_history_record.h>
#include <parameters/parameter_access_metrics.h>
#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>
#include <parameters/impl/internal_string_fmt_helpers.h>
#include <parameters/impl/internal_cstring.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <limits>
#include <any>
#include <span>
#include <algorithm>
#include <cassert>
#include <stdexcept>

#include <parameters/sourceref_defstart.h>

namespace parameters {

	// --------------------------------------------------------------------------------------------------

	class HistoryRecord;
	using HistoryRecordPtr = HistoryRecord *;

	// Definition of various parameter types.

	// This is the base class, i.e. the common interface for all parameter types.
	// 
	// It defines the least common denominator of the API:
	// - parameter name
	// - how to get and set the parameter value using string values (used, f.e., when sourcing from JSON input)
	// - keeping track and reporting on the usage statistics of this particular parameter, i.e. when was it used and has its value been tweaked along the way?
	//
	// NOTE:
	// the new implementation does away with virtual functions, reducing the parameter class instance footprint,
	// by employing the CRTP technique (https://www.foonathan.net/2021/10/crtp-interface/ & https://en.wikipedia.org/wiki/Curiously_recurring_template_pattern).
	//
	class Param {
	protected:
		Param(std::string_view name, std::string_view comment, ParamsVector &owner, ParamState state = {}, ParamType type = UNKNOWN_PARAM);
		Param(internal::DummyForDllCrossBoundaryImport dummy);

		using cstring = internal::cstring;

	public:
		using ClassPtr = Param *;

		static constexpr const ParamType TypeId = UNKNOWN_PARAM;

		virtual ~Param();

		const char *name_str() const noexcept;
		const char *info_str() const noexcept;

		constexpr ParamType type() const noexcept
		{
			return type_;
		}
		constexpr bool is_type_of(const ParamType t) const noexcept
		{
			return type_ == t;
		}

		template <class T,
			std::enable_if_t<is_parameter_type<T, T>::value, bool> = true>
		T* as_ptr(void)
		{
			LIBPRMTR_DBG_HIT();
			if (!this->is_type_of(T::type())) {
				return nullptr;
			}
			else {
				T* p = reinterpret_cast<T*>(this);
				assert(p != nullptr);
				return p;
			}
		}

		template <class T,
			std::enable_if_t<is_parameter_type<T, T>::value, bool> = true>
		T& cast_as(void)
		{
			LIBPRMTR_DBG_HIT();
			T* p = this->as_ptr<T>();
			if (p == nullptr) {
				throw std::invalid_argument("parameter is not of required type");
			}
			return *p;
		}

		bool is_set() const noexcept;
		bool is_set_to_non_default_value() const noexcept;
		bool has_faulted() const noexcept;

		bool is_locked() const noexcept;
		void lock(bool locking = true);

		// Signal a (recoverable) fault; used, together with has_faulted() and reset_fault(), by the parameter classes' internals when,
		// f.e., a string value doesn't parse or fails to pass a parameter's validation checks.
		//
		// This signal remains signaled until the next call to reset_fault().
		// 
		// DO NOTE that any subsequent parameter value *write* operations for this parameter will internally *reset* the fault state,
		// thus using a clean slate against which the next parse+write (validation+modify checks) will be checked for (new) faults.
		//
		// DO NOTE that each call to `fault()` will bump the error signal count (statistics) for this parameter, hence any 
		// application-level reporting of parameter usage statistics will not miss to report these faults from having occurred.
		void fault() noexcept;

		// Reset the fault state of this parameter, so any subsequent write operation will not be aborted/skipped any more.
		// 
		// Is used to turn the fault signaled state OFF and parse+write a new incoming value.
		void reset_fault() noexcept;

		ParamsVector &owner() const noexcept;

		// Unregister this Param from the owner's list.
		// This breaks the reference cycle and is part of the Param cleanup phase when end-of-life has been reached.
		void release_from_owner();

		const access_counts_t &access_counts() const noexcept;

		// Reset the access count statistics in preparation for the next run.
		// The current run's access count statistics will be lost, unless you have pushed a historic event before.
		void reset_access_counts() noexcept;

		// -----------------------------------------------------------------------------------------

		Param(const Param &o) = delete;
		Param(Param &&o) = delete;
		Param(const Param &&o) = delete;

		Param &operator=(const Param &other) = delete;
		Param &operator=(Param &&other) = delete;
		Param &operator=(const Param &&other) = delete;

		// -----------------------------------------------------------------------------------------

		// History
		//
		// Param value history is a stack of recorded Param values, (obviously) starting with the *default value*
		// and ending with the *current value*.
		//
		// You can *push* and *pop* historic events, where push records the current value and pop restores the
		// latest historic value back into the current value.
		//
		// Incidentally, statistics are tracked per historic period, i.e. *push* will record a copy of the current
		// access statistics, while *pop* will discard the latest, current access statistics by restoring the
		// statistics as they were recorded for the popped historic value.
		//
		// Example Use:
		// 
		// This facilitates "experimental use" of Params which is not counted in the grand theme of things by
		// first setting up the Params as you'ld want for regular operations. Then, when you start an
		// "experimental episode", e.g. trying a few Param values and benchmarking them (using MCMC or other
		// mechanisms), you *push* a historic event: the Param value and statistics are copied (pushed)
		// onto the history stack and you are free to do with and *to* the Param value whatever you like during
		// the experiment.
		// Then, once the experiment has completed, you may with to KEEP or DISCARD the current Param value
		// (which possibly represents the "best" Param value coming out of this experiment!) by keeping the
		// historic record as-is or by *popping* the history stack, restoring the Param value from before
		// the start of the statistics.
		//
		// To further facilitate experiments and other usage, we support nested historic episodes, i.e.
		// you can *pop* a single historic event or *rewind* to a known older historic state (which is equivalent
		// to popping one or more historic events recorded in the history stack).
		// This is why the *push* operation returns an integer index into the history stack: this may be
		// recorded by the caller and used later on for rewinding to the Param state as it was just before the
		// *push* action.
		//


		// Push `title` event onto the history stack.
		// 
		// Return the index to the previous state, as it was before the *push*,
		// which MAY be passed to `pop_historic_event()` at the end of the event's code chunk.
		//
		// > NOTE that the returned event index is always larger than zero: a 'zero' history index signifies
		// > "no history snapshot available" in our API.
		//
		// This allows one to code simple push/pop sequences like these:
		// 
		//     ... // []
		//     int a = push_historic_event("a");
		//     ... // [a]
		//     int b = push_historic_event("b");
		//     ... // [a, b]
		//     pop_historic_event(b);  // pops the 'b' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // [a]
		//     pop_historic_event(a);  // pops the 'a' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // []
		//     
		historic_snapshot_index_t push_historic_event(std::string_view title) {
			// TODO
			return -1;
		}

		// Pop one historic event. When the history stack is empty, the operation is a no-op.
		//
		// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
		void pop_historic_event(historic_snapshot_index_t event = 0) {
			// TODO
		}

		void rewind_history_to(historic_snapshot_index_t event) {
			pop_historic_event(event);
		}

		// NOTE: produces the index of the last available historic snapshot.
		// Returns 0 when there's no history available.
		historic_snapshot_index_t get_current_historic_event_index(void) const noexcept {
			// TODO
			return {};
		}

		const HistoryRecord &get_historic_event(historic_snapshot_index_t event) const {
			// TODO
			static HistoryRecord rec{};
			return rec;
		}

		// Produce the individual statistics of the history states in the given range.
		// 
		// This is a useful utility when you wish to know/report the usage statistics of the historic events
		// you're about to pop:
		//
		//     auto records = get_historic_statistics(index);
		//     rewind_history_to(index);
		//     report_on_experiment_XYZ(records, ...);
		//
		// The `end_index` historic event is excluded for the reported range: this is congruent with
		// usual range specs as done elsewhere: *inclusive* start marker, *exclusive* end marker.
		//
		// Out of range historic event indexes are clipped to the available range.
		std::vector<HistoryRecordPtr> get_historic_statistics(historic_snapshot_index_t start_index = 1, historic_snapshot_index_t end_index = std::numeric_limits<historic_snapshot_index_t>::max()) {
			if (start_index == 0)
				start_index = 1;
			if (end_index == 0) {
				throw std::invalid_argument("end_index must be 1 or greater; history snapshot indexes are 1-based and you cannot specify a *negative* amount of history to fetch!");
			}
			if (history_) {
				// note: specified indexes are 1-based, hence we need to correct for that in the code below.
				std::vector<HistoryRecord> &h = *history_;
				assert(history_->size() + 1 <= std::numeric_limits<historic_snapshot_index_t>::max());
				historic_snapshot_index_t endidx = std::min(end_index, historic_snapshot_index_t(history_->size() + 1));
				endidx--;
				start_index--;
				auto len = endidx - start_index;
				std::vector<HistoryRecordPtr> rv{};
				rv.reserve(len);
				for (historic_snapshot_index_t idx = start_index; idx < endidx; len++) {
					rv.push_back(&h[idx]);
				}
				return rv;
			}
			// otherwise: empty result :: NIL
			return {};
		}

		void clear_history(void) {
			if (history_) {
				for (HistoryRecord& elem : *history_) {
					destroy_snapshot(elem);
				}
				delete history_;
				history_ = nullptr;
			}
		}

		// -----------------------------------------------------------------------------------------

		virtual HistoryRecord get_snapshot(void) const = 0;
		virtual bool reset_to_snapshot(const HistoryRecord &data) = 0;
#if 0
		virtual void destroy_snapshot(const HistoryRecord* &ref) = 0;   // unfortunetaly: not so easy to code clear_history() then...
#else
		virtual void destroy_snapshot(HistoryRecord &ref) = 0;
#endif

		// -----------------------------------------------------------------------------------------

		// Fetches the (possibly formatted) value of the param as a string; see the ValueFetchPurpose
		// enum documentation for detailed info which purposes are counted in the access statistics
		// and which aren't.
		virtual std::string value_str(ValueFetchPurpose purpose) const = 0;

		// Fetches the (formatted for print/display) value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string formatted_value_str() const {
			// TODO
			return value_str(VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY);
		}

		// Fetches the (raw, parseble for re-use via set_value() & for storing to serialized text data format files) value of the param as a string and DOES add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string raw_value_str() const {
			return value_str(VALSTR_PURPOSE_RAW_DATA_4_INSPECT);
		}

		// Fetches the (formatted for print/display) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string formatted_default_value_str() const {
			return value_str(VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY);
		}

		// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string raw_default_value_str() const {
			return value_str(VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT);
		}

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string value_type_str() const {
			// TODO
			return value_str(VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY);
		}

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *print/write-to-file* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		virtual std::string raw_value_type_str() const {
			return value_str(VALSTR_PURPOSE_TYPE_INFO_4_INSPECT);
		}

		enum FormatAsMode {
			FMT_AS_REGULAR = 0,
			FMT_AS_QUOTED,
			FMT_AS_JSON
		};

		// Fetches the (formatted for print/display) value+type+metadata representation of the param
		// as a string and does not add this access to the read counter tally.
		// This method is provided as a means to easily print any Param instance as a direct argument
		// to std::format or {fmt}::format.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
#if defined(FMT_VERSION)
		template <typename FormatterT>
		auto format_param_as(FormatterT &fmter, fmt::format_context &ctx) const -> decltype(ctx.out()) {
			auto fmtstr = fmter.format_spec_str;
			auto quote = fmter.quote_mode;
			if (fmtstr.empty()) {
				if (fmter.json_mode) {
					fmtstr = "{name: %F, type: %T, value: %V, comment: %C}";
					quote = '"';
				}
				else {
					fmtstr = "%F (%T) = %V";
				}
			}
			std::string c_as_str = format_param_as(fmtstr, quote);
			
			auto out = fmter.format(c_as_str, ctx);
			return out;
		}
#endif
		template <typename FormatterT>
		auto format_param_as(FormatterT &fmter, std::format_context &ctx) const -> decltype(ctx.out()) {
			auto fmtstr = fmter.format_spec_str;
			auto quote = fmter.quote_mode;
			if (fmtstr.empty()) {
				if (fmter.json_mode) {
					fmtstr = "{name: %F, type: %T, value: %V, comment: %C}";
					quote = '"';
				} else {
					fmtstr = "%F (%T) = %V";
				}
			}
			std::string c_as_str = format_param_as(fmtstr, quote);

			auto out = fmter.format(c_as_str, ctx);
			return out;
		}
		std::string format_param_as(std::string_view format, char quote = 0 /* '"' */) const {
			auto pct = format.find_first_of('%');
			if (pct == std::string_view::npos) {
				// no % found in format spec, hence *nothing* to format from the parameter value/name/... fields, i.e. copy verbatim:
				return std::string{format};
			}
			std::string dst;
			dst.reserve(format.length() + 100);
			if (pct > 0) {
				dst.append(format, 0, pct);
			}
			auto offset = pct;
			for (;;) {
				// handle %-field:
				/* %F = field name          */													 \
				/* %V = field value         */													 \
				/* %R = raw field value     */													 \
				/* %C = field comment       */													 \
				assert(format[offset] == '%');
				offset++;
				switch (format[offset]) {
				case '%':
					// one literal '%':
					dst += '%';
					offset++;
					break;

				case 'F':
					dst += mk_quoted_string(name_str(), quote);
					offset++;
					break;

				case 'V':
					dst += mk_quoted_string(formatted_value_str(), quote);
					offset++;
					break;

				case 'R':
					dst += mk_quoted_string(raw_value_str(), quote);
					offset++;
					break;

				case 'T':
					dst += mk_quoted_string(value_type_str(), quote);
					offset++;
					break;

				case 'I':
				case 'C':
					dst += mk_quoted_string(info_str(), quote);
					offset++;
					break;

				default:
					// mistake -- copy as-is:
					break;
				}

				pct = format.find_first_of('%', offset);
				if (pct == std::string_view::npos) {
					// no further % fields found in format spec, hence copy remainder verbatim:
					pct = format.length();
					if (pct > offset) {
						dst.append(format, offset, pct - offset);
					}
					return dst;
				}
				if (pct > offset) {
					dst.append(format, offset, pct - offset);
				}
				offset = pct;
			}
		}
		std::string format_param_as(const std::string &format, char quote = 0 /* '"' */) const {
			std::string_view fmt_view(format);
			return format_param_as(fmt_view, quote);
		}

		// generic:
		virtual bool parse_value(std::string_view v) = 0;

		// specific:
		// void set_value(const T& v);

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
#if 0  //-- disabled as they are easily confused with the derived classes' operator= ; use parse_value() instead.
		void operator=(const char *value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
		void operator=(const std::string &value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
		void operator=(std::string_view value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
#endif

		// catch-all for undesired V types, quite like https://stackoverflow.com/questions/12877546/how-do-i-avoid-implicit-conversions-on-non-constructing-functions
		template <class V>
		void operator=(const V value) = delete;

		const std::string operator + (void) const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return value_str(ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY);
		}

		// Optionally the `source_vec` can be used to source the value to reset the parameter to.
		// When no source vector is specified, or when the source vector does not specify this
		// particular parameter, then its value is reset to the default value which was
		// specified earlier in its constructor.
		virtual void ResetToDefault(const ParamsVectorSet *source_vec = nullptr) = 0;
		void ResetToDefault(const ParamsVectorSet &source_vec)
		{
			LIBPRMTR_DBG_HIT();
			ResetToDefault(&source_vec);
		}

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------

	public:
		// operator T() const noexcept;
		// operator const T &() const noexcept;
		// operator const T *() const noexcept;
		 
		// void operator=(T value);
		// void operator=(const T &value);
		// void operator=(const T *value);

		//const TypedParamClass::ValueType& operator () (void) const noexcept;

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept = 0;

		using CLI11_function = std::function<void (std::int64_t)>;

		virtual CLI11_function as_CLI11_func() = 0;

#if 0
		virtual CLI::Option as_CLI11_Option(CLI::App *parent) = 0;
#endif
#endif

		//virtual const char* c_str() const = 0;
		virtual std::string str() const = 0;

		virtual bool empty() const noexcept = 0;

		// the Param::set_value methods will not be considered by the compiler here, resulting in at least 1 compile error in params.cpp,
		// due to this nasty little blurb:
		//
		// > Member lookup rules are defined in Section 10.2/2
		// >
		// > The following steps define the result of name lookup in a class scope, C.
		// > First, every declaration for the name in the class and in each of its base class sub-objects is considered. A member name f
		// > in one sub-object B hides a member name f in a sub-object A if A is a base class sub-object of B. Any declarations that are
		// > so hidden are eliminated from consideration.          <-- !!!
		// > Each of these declarations that was introduced by a using-declaration is considered to be from each sub-object of C that is
		// > of the type containing the declara-tion designated by the using-declaration. If the resulting set of declarations are not
		// > all from sub-objects of the same type, or the set has a nonstatic member and includes members from distinct sub-objects,
		// > there is an ambiguity and the program is ill-formed. Otherwise that set is the result of the lookup.
		//
		// Found here: https://stackoverflow.com/questions/5368862/why-do-multiple-inherited-functions-with-same-name-but-different-signatures-not
		// which seems to be off-topic due to the mutiple-inheritance issues discussed there, but the phrasing of that little C++ standards blurb
		// is such that it applies to our situation as well, where we only replace/override a *subset* of the available set_value() methods from
		// the Params class. Half a year later and I stumble across that little paragraph; would never have thought to apply a `using` statement
		// here, but it works! !@#$%^&* C++!
		//
		// Incidentally, the fruity thing about it all is that it only errors out for StringParam in params.cpp, while a sane individual would've
		// reckoned it'd bother all four of them: IntParam, FloatParam, etc.

		//const TypedParamClass::ValueType &value() const noexcept;

#if 0
		TypedParamClass::ParamOnModifyFunction* set_on_modify_handler(TypedParamClass::ParamOnModifyFunction* on_modify_f);
		void clear_on_modify_handler();
		TypedParamClass::ParamOnParseFunction* set_on_parse_handler(TypedParamClass::ParamOnParseFunction* on_parse_f);
		void clear_on_parse_handler();
		TypedParamClass::ParamOnFormatFunction* set_on_format_handler(TypedParamClass::ParamOnFormatFunction* on_format_f);
		void clear_on_format_handler();
#endif

#if 0
		template<std::output_iterator<char> It>
		It format_to(It out) const;
#endif

	protected:
		internal::cstring name_{}; // name of this parameter
#if 01
		// TODO(?): store this one in the owning ParamsVector: it's used rarely and should be kept out of the way, Param-storage-cost wise.
		internal::cstring info_{}; // for menus
#endif

		ParamsVector &owner_;

		std::vector<HistoryRecord> *history_{nullptr};			// DESIGN: NOT to be a std::unique_ptr: see clear_history()

#if 0
		ConcreteParamType::ParamValueContainer value_;
		ConcreteParamType::ParamValueContainer default_;
#endif

		mutable access_counts_t access_counts_{};

		// Note: after inspecting the Param class layout using MSVC struct layout view, it turns out there's no benefit at all
		// to using bitfields for most of these, so we do without...

		ParamType type_{};

		ParamState state_{};

		uint8_t b_surplus_{0};

		// Extra trick for memory-compressed BoolParam/Int8Param/Int16Param: 
		// we include those specific values in here, so they get *packed* into the base class layout, 
		// which reduces the footprint for BoolParam type variables.
		//
		// This is a very cheap trick (in both senses ;-) ) and would not work for the other (larger) Param types as their
		// raw values take up more than 2 bytes each.
		uint16_t b_value_{0};
		uint16_t b_default_{0};
	};

	// --------------------------------------------------------------------------------------------------

#if 0

	template <typename ConcreteParamType, class Assistant>
	class ConcreteParamCore: public Param {
	public:
		using Param::Param;
		using Param::operator=;

	protected:
		ConcreteParamType::ParamValueContainer value_;
		ConcreteParamType::ParamValueContainer default_;
	};

#endif

} // namespace 

// --------------------------------------------------------------------------------------------------

#include <parameters/sourceref_defend.h>

#endif

