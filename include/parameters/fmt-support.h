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
    /* parse is inherited from formatter<string_view>. */                                    \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
    auto format(const parameters::Type &c, format_context &ctx) const -> decltype(ctx.out()) {        \
		auto out = ctx.out();                                                                \
		out = fmt::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		auto c_as_str = c.format_param_as();	       										 \
		out = format(c_as_str, ctx);			                              		         \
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
    /* parse is inherited from formatter<string_view>. */                                    \
                                                                                             \
	using formatter<std::string_view>::format;												 \
																							 \
    auto format(const parameters::Type &c, format_context &ctx) const -> decltype(ctx.out()) {        \
		auto out = ctx.out();                                                                \
		out = std::format_to(out, "[");                                                      \
		ctx.advance_to(out);                                                                 \
                                                                                             \
		auto c_as_str = c.format_param_as();	       										 \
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

#define DECL_FMT_FORMAT_PARAMOBJTYPE(Type)                                                   \
	DECL_FMT_FORMAT_PARAMOBJTYPE_4_STD_FORMAT(Type)                                          \
	DECL_FMT_FORMAT_PARAMOBJTYPE_4_FMT(Type)


#endif 
