// showcase basic libparameters usage while using both generic and specialized Param class references, e.g. when
// keeping run-time-instanciated parameter instances in a collection and dispatching tasks while using these
// (specialized) instances for direct variable value access, i.e. when you want to have a disparate set of
// parameters behave like regular, typed, C/C++ variables everywhere possible.
//
// example does not use any framework or library to parse command line arguments.

#include <parameters/parameters.h>

#include <iostream>
#include <format>
#include <type_traits>
#include <expected>
#include <cassert>

using namespace parameters;

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}

namespace {

	struct ErrorConditionMsg {
		std::string info_message;
		enum ErrorCondition: uint32_t {
			NO_ERROR = 0,
			UNKNOWN_FAILURE,
			FAILURE_A,
			FAILURE_B,
		} condition                {UNKNOWN_FAILURE};
	};

	// task X uses a dedicated paramaeter of type X:
	template<class ParamT>
	class Task {
	protected:
		ParamT &param;

	public:
		Task(ParamT &arg);
		~Task();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	// Here follows a set of task classes, each with their own (typed) parameter:
	class Task_w_int: public Task<IntParam> {
	public:
		~Task_w_int();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	class Task_w_float: public Task<FloatParam> {
	public:
		~Task_w_float();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	class Task_w_int16: public Task<Int16Param> {
	public:
		~Task_w_int16();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	class Task_w_uint16: public Task<UInt16Param> {
	public:
		~Task_w_uint16();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	class Task_w_string: public Task<StringParam> {
	public:
		~Task_w_string();

		std::expected<int, ErrorConditionMsg> do_the_work();
	};

	// and here's a manager/dispatcher class which generates the tasks at run-time,
	// keeps track of them in a simple std::vector-based queue and, at the end,
	// dispatched each of the generated tasks in order, making sure their related
	// parameter(s) are properly cast/matched.

	class Manager {
		struct TaskInfo {
			Param* parameter{nullptr};
		};

		std::vector<TaskInfo> job_data;

	public:
		void generate_the_jobs();
		void list_the_pending_jobs();
		void execute_the_pending_jobs();

		void do_it_all();
	};

	// -------------------- implementing the above --------------------

	template<class ParamT>
	Task<ParamT>::Task(ParamT &arg): param(arg) {}

	template<class ParamT>
	Task<ParamT>::~Task() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	template<class ParamT>
	std::expected<int, ErrorConditionMsg> Task<ParamT>::do_the_work() {
		std::cerr << std::format("BASE TASK do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		return std::unexpected({"Well, I'll be buggered!", ErrorConditionMsg::FAILURE_A});
	}

	// Here follows a set of task classes, each with their own (typed) parameter:

	Task_w_int::~Task_w_int() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	std::expected<int, ErrorConditionMsg> Task_w_int::do_the_work() {
		std::cerr << std::format("TASK<int> do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		assert(param.is_type_of(/* constexpr */ IntParam::type())); // INT_PARAM
		IntParam &p = param.cast_as<IntParam>();
		return 1 + 2 * p;
	}

	// --------

	Task_w_float::~Task_w_float() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	std::expected<int, ErrorConditionMsg> Task_w_float::do_the_work() {
		std::cerr << std::format("TASK<float> do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		assert(param.is_type_of(/* constexpr */ FloatParam::type())); // FLOAT_PARAM
		FloatParam &p = param.cast_as<FloatParam>();
		return int(1 + 2 * p);
	}

	// --------

	Task_w_int16::~Task_w_int16() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	std::expected<int, ErrorConditionMsg> Task_w_int16::do_the_work() {
		std::cerr << std::format("TASK<int16_t> do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		assert(param.is_type_of(/* constexpr */ Int16Param::type()));
		Int16Param &p = param.cast_as<Int16Param>();
		return 1 + 2 * p;
	}

	// --------

	Task_w_uint16::~Task_w_uint16() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	std::expected<int, ErrorConditionMsg> Task_w_uint16::do_the_work() {
		std::cerr << std::format("TASK<uint16_t> do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		assert(param.is_type_of(/* constexpr */ UInt16Param::type()));
		UInt16Param &p = param.cast_as<UInt16Param>();
		return 1 + 2 * p;
	}

	// --------

	Task_w_string::~Task_w_string() {
		std::cerr << std::format("TASK {} destructor, w. parameter {}: type {}: {}\n", __func__, param.name_str(), param.type(), param.formatted_value_str());
	}

	std::expected<int, ErrorConditionMsg> Task_w_string::do_the_work() {
		std::cerr << std::format("TASK<string> do_the_work(), w. parameter {}: type {}: {}\n", param.name_str(), param.type(), param.formatted_value_str());
		assert(param.is_type_of(/* constexpr */ StringParam::type()));
		StringParam &p = param.cast_as<StringParam>();
		std::string s = p;
		return 1 + 2 * s.size();
	}

	// --------

	// as per https://www.g-truc.net/post-0708.html
	template <typename T, std::size_t N>
	constexpr std::size_t countof(T const (&)[N]) noexcept
	{
		return N;
	}

	void Manager::generate_the_jobs() {
		static const ParamType param_types[] = {
			INT_PARAM,
			INT_PARAM,
			INT_PARAM,
			STRING_PARAM,
			UINT16_PARAM,
			INT16_PARAM,
			FLOAT_PARAM,
			FLOAT_PARAM,
			FLOAT_PARAM,
			UINT16_PARAM,
			STRING_PARAM,
		};
		constexpr static const int param_count = 30;

		std::cerr << std::format("EXEC: {}\n", __func__);

		for (int i = 0; i < param_count; i++) {
			auto type = param_types[i % countof(param_types)];

			struct TaskInfo ti;

			switch (type) {
			default:
				assert(false && "Should never get here.");

			case INT_PARAM:
				ti.parameter = new IntParam(1001 + i, std::format("param_{}_{:03}", IntParam::type(), i + 1).c_str(), "", ParamsManager());
				break;

			case STRING_PARAM:
				ti.parameter = new StringParam(std::format("str{}", 1001 + i), std::format("param_{}_{:03}", StringParam::type(), i + 1).c_str(), "", ParamsManager());
				break;

			case UINT16_PARAM:
				ti.parameter = new UInt16Param(1001 + i, std::format("param_{}_{:03}", UInt16Param::type(), i + 1).c_str(), "", ParamsManager());
				break;

			case INT16_PARAM:
				ti.parameter = new Int16Param(1001 + i, std::format("param_{}_{:03}", Int16Param::type(), i + 1).c_str(), "", ParamsManager());
				break;

			case FLOAT_PARAM:
				ti.parameter = new FloatParam(1001 + i, std::format("param_{}_{:03}", FloatParam::type(), i + 1).c_str(), "", ParamsManager());
				break;
			}

			job_data.push_back(ti);
		}
	}

	void Manager::list_the_pending_jobs() {
		std::cerr << std::format("EXEC: {}\n", __func__);

		std::cerr << std::format("Parameter list:\n");
		for (const auto& el : job_data) {
			std::cerr << std::format("  {}\n", el.parameter->formatted_value_str());
		}
	}

	void Manager::execute_the_pending_jobs() {
		std::cerr << std::format("EXEC: {}\n", __func__);

		static const ErrorConditionMsg no_err{"", ErrorConditionMsg::NO_ERROR};

		int lump_sum = 0;

		for (const auto& el : job_data) {
			auto type = el.parameter->type();
			int result = 0;
			ErrorConditionMsg err;

			switch (type) {
			default:
				assert(false && "Should never get here.");

			case INT_PARAM:
			{
				assert(el.parameter->as_ptr<IntParam>() != nullptr);
				auto& t = el.parameter->cast_as<IntParam>();

				// set up the task
				Task_w_int task(t);

				// exec task:

				// error C3695: 'std::expected<int,`anonymous-namespace'::ErrorConditionMsg>': cannot decompose a type containing an anonymous union or struct
				auto rv = task.do_the_work();
				result = rv.value_or(0);
				err = rv.error_or(no_err);
			}
				break;

			case STRING_PARAM:
			{
				assert(el.parameter->as_ptr<StringParam>() != nullptr);
				auto& t = el.parameter->cast_as<StringParam>();

				// set up the task
				Task_w_string task(t);

				// exec task:

				// error C3695: 'std::expected<int,`anonymous-namespace'::ErrorConditionMsg>': cannot decompose a type containing an anonymous union or struct
				auto rv = task.do_the_work();
				result = rv.value_or(0);
				err = rv.error_or(no_err);
			}
			break;

			case UINT16_PARAM:
			{
				assert(el.parameter->as_ptr<UInt16Param>() != nullptr);
				auto& t = el.parameter->cast_as<UInt16Param>();

				// set up the task
				Task_w_uint16 task(t);

				// exec task:

				// error C3695: 'std::expected<int,`anonymous-namespace'::ErrorConditionMsg>': cannot decompose a type containing an anonymous union or struct
				auto rv = task.do_the_work();
				result = rv.value_or(0);
				err = rv.error_or(no_err);
			}
			break;

			case INT16_PARAM:
			{
				assert(el.parameter->as_ptr<Int16Param>() != nullptr);
				auto& t = el.parameter->cast_as<Int16Param>();

				// set up the task
				Task_w_int16 task(t);

				// exec task:

				// error C3695: 'std::expected<int,`anonymous-namespace'::ErrorConditionMsg>': cannot decompose a type containing an anonymous union or struct
				auto rv = task.do_the_work();
				result = rv.value_or(0);
				err = rv.error_or(no_err);
			}
			break;

			case FLOAT_PARAM:
			{
				assert(el.parameter->as_ptr<FloatParam>() != nullptr);
				auto& t = el.parameter->cast_as<FloatParam>();

				// set up the task
				Task_w_float task(t);

				// exec task:

				// error C3695: 'std::expected<int,`anonymous-namespace'::ErrorConditionMsg>': cannot decompose a type containing an anonymous union or struct
				auto rv = task.do_the_work();
				result = rv.value_or(0);
				err = rv.error_or(no_err);
			}
			break;
			}

			lump_sum += result;

			std::cerr << std::format("executed task: {}: {} --> {} / {}\n", el.parameter->name_str(), el.parameter->formatted_value_str(), result, lump_sum);
		}

		assert(lump_sum == 1000000);
	}

	void Manager::do_it_all() {
		generate_the_jobs();
		list_the_pending_jobs();
		execute_the_pending_jobs();

		// report parameter usage across the board:
	}

	static void run_demo(void) {
		Manager mgr;

		mgr.do_it_all();
	}
}


#if defined(BUILD_MONOLITHIC)
#define main param_casting_dispatching_example_main
#endif

extern "C"
int main(void) {
	run_demo();
	return 0;
}

