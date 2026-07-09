// 
// Support code for FMT library usage within and without libparameters.
//

#ifndef PARAMETERS_FMT_SUPPORT_H_
#define PARAMETERS_FMT_SUPPORT_H_

#include <parameters/dll_export_helper.h>

#include <fmt/base.h>
#include <fmt/format.h>

#include <functional>
#include <format>

// do we use {fmt} library?
#if defined(FMT_VERSION)

#define DECL_FMT_FORMAT_PARAMENUMTYPE_4_FMT(Type)                                            \
                                                                                             \
} /* close current namespace parameters */                                                   \
                                                                                             \
namespace fmt {                                                                              \
                                                                                             \
  template <>                                                                                \
  struct formatter<parameters::Type> : public formatter<std::string_view> {                  \
    /* parse is inherited from formatter<string_view>. */                                    \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
    auto format(parameters::Type c, format_context &ctx) const -> decltype(ctx.out()) {      \
		auto out = ctx.out();                                                                \
		out = fmt::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		auto c_as_str = parameters::format_as(c);											 \
		out = format(c_as_str, ctx);			                              		         \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		return fmt::format_to(out, "]");                                                     \
	}																						 \
  };                                                                                         \
                                                                                             \
}                                                                                            \
                                                                                             \
namespace parameters {                                                                       \
  /* re-open namepsace parameters */

#else

#define DECL_FMT_FORMAT_PARAMENUMTYPE_4_FMT(Type)               /**/

#endif

// and the one for std::format
#define DECL_FMT_FORMAT_PARAMENUMTYPE_4_STD_FORMAT(Type)                                     \
                                                                                             \
} /* close current namespace parameters */                                                   \
                                                                                             \
namespace std {                                                                              \
                                                                                             \
  template <>                                                                                \
  struct formatter<parameters::Type> : public formatter<std::string_view> {                  \
    /* parse is inherited from formatter<string_view>. */                                    \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
    auto format(parameters::Type c, format_context &ctx) const -> decltype(ctx.out()) {      \
		auto out = ctx.out();                                                                \
		out = std::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		auto c_as_str = parameters::format_as(c);											 \
		out = format(c_as_str, ctx);			                              		         \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		return std::format_to(out, "]");                                                     \
	}                                                                                        \
  };                                                                                         \
                                                                                             \
}                                                                                            \
                                                                                             \
namespace parameters {                                                                       \
  /* re-open namepsace parameters */

#define DECL_FMT_FORMAT_PARAMENUMTYPE(Type)													 \
	DECL_FMT_FORMAT_PARAMENUMTYPE_4_STD_FORMAT(Type)	                                     \
	DECL_FMT_FORMAT_PARAMENUMTYPE_4_FMT(Type)



// do we use {fmt} library?
#if defined(FMT_VERSION)

#define DECL_FMT_FORMAT_PARAMOBJTYPE_4_FMT(Type)                                             \
                                                                                             \
} /* close current namespace parameters */                                                   \
                                                                                             \
namespace fmt {                                                                              \
                                                                                             \
  template <>                                                                                \
  struct formatter<parameters::Type> : public formatter<std::string_view> {                  \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
	bool quoted_mode{false};																 \
	bool json_mode{false};																	 \
																							 \
  protected:																				 \
	unsigned int brace_depth{0};															 \
																							 \
  public:																					 \
	std::string format_spec_str{};															 \
																							 \
	/* e.g. 'q:{var: %F, comment: %C}' */													 \
	template<class ParseContext>															 \
	constexpr ParseContext::iterator parse(ParseContext& ctx) {								 \
		auto it = ctx.begin();																 \
		if (*it == 'q') {																	 \
			quoted_mode = true;																 \
			it++;																			 \
		} else if (*it == 'j') {															 \
			json_mode = true;																 \
			it++;																			 \
		}																					 \
		if (*it == ':') {																	 \
			it++;																			 \
			/* advanced format, where   */													 \
			/* %F = field name          */													 \
			/* %V = field value         */													 \
			/* %R = raw field value     */													 \
			/* %C = field comment       */													 \
			while (it != ctx.end()) {														 \
				if (*it == '{') {															 \
					brace_depth++;															 \
				} else if (*it == '}') {													 \
					if (brace_depth == 0)													 \
						break;																 \
					brace_depth--;															 \
				}																			 \
				format_spec_str += *it;														 \
				it++;																		 \
			}																				 \
		}																					 \
		if (it != ctx.end() && *it != '}')													 \
			throw std::format_error("Invalid format args for parameters::Param.");			 \
		return it;																			 \
	}																						 \
																							 \
	template<class FmtContext>                                                               \
    auto format(const parameters::Type &c, FmtContext &ctx) const -> decltype(ctx.out()) {   \
		auto out = ctx.out();                                                                \
		out = fmt::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		out = c.format_param_as(*this, ctx);	       								         \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		return fmt::format_to(out, "]");                                                     \
    }                                                                                        \
  };                                                                                         \
                                                                                             \
}                                                                                            \
                                                                                             \
namespace parameters {                                                                       \
  /* re-open namepsace parameters */

#else

#define DECL_FMT_FORMAT_PARAMOBJTYPE_4_FMT(Type)                                                 /**/
                                                                                             
#endif

#define DECL_FMT_FORMAT_PARAMOBJTYPE_4_STD_FORMAT(Type)                                      \
                                                                                             \
} /* close current namespace parameters */                                                   \
                                                                                             \
namespace std {                                                                              \
                                                                                             \
  template <>                                                                                \
  struct formatter<parameters::Type> : public formatter<std::string_view> {                  \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
	bool quoted_mode{false};																 \
	bool json_mode{false};																	 \
																							 \
  protected:																				 \
	unsigned int brace_depth{0};															 \
																							 \
  public:																					 \
	std::string format_spec_str{};															 \
																							 \
	/* e.g. 'q:{var: %F, comment: %C}' */													 \
	template<class ParseContext>															 \
	constexpr ParseContext::iterator parse(ParseContext& ctx) {								 \
		auto it = ctx.begin();																 \
		if (*it == 'q') {																	 \
			quoted_mode = true;																 \
			it++;																			 \
		} else if (*it == 'j') {															 \
			json_mode = true;																 \
			it++;																			 \
		}																					 \
		if (*it == ':') {																	 \
			it++;																			 \
			/* advanced format, where   */													 \
			/* %F = field name          */													 \
			/* %V = field value         */													 \
			/* %R = raw field value     */													 \
			/* %C = field comment       */													 \
			while (it != ctx.end()) {														 \
				if (*it == '{') {															 \
					brace_depth++;															 \
				} else if (*it == '}') {													 \
					if (brace_depth == 0)													 \
						break;																 \
					brace_depth--;															 \
				}																			 \
				format_spec_str += *it;														 \
				it++;																		 \
			}																				 \
		}																					 \
		if (it != ctx.end() && *it != '}')													 \
			throw std::format_error("Invalid format args for parameters::Param.");			 \
		return it;																			 \
	}																						 \
																							 \
	template<class FmtContext>                                                               \
    auto format(const parameters::Type &c, FmtContext &ctx) const -> decltype(ctx.out()) {   \
		auto out = ctx.out();                                                                \
		out = fmt::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		out = c.format_param_as(*this, ctx);	       								         \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		return fmt::format_to(out, "]");                                                     \
    }                                                                                        \
  };                                                                                         \
                                                                                             \
}                                                                                            \
                                                                                             \
namespace parameters {                                                                       \
  /* re-open namepsace parameters */

#define DECL_FMT_FORMAT_PARAMOBJTYPE(Type)                                                   \
	DECL_FMT_FORMAT_PARAMOBJTYPE_4_STD_FORMAT(Type)                                          \
	DECL_FMT_FORMAT_PARAMOBJTYPE_4_FMT(Type)


#endif 
