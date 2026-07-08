
#ifndef _LIB_PARAMS_IMPL_HELPERS_CSTRING_H_
#define _LIB_PARAMS_IMPL_HELPERS_CSTRING_H_

#include <parameters/dll_export_helper.h>

#include <cassert>
#include <cstdint>
#include <string>
#include <exception>

namespace parameters {

	namespace internal {

		// used internally. basically a std::string without the space cost of SSO (Small String Optimization).
		// `cstring` is more akin to C `const char *` / `char *` with the addition of having auto-cleanup via
		// C++ destructor, so "no worries, mate!"  :-)
		class PARAMLIB_DLL_API cstring final {
		public:
			cstring() : _data(nullptr) {};
		public:
			cstring(const char *s) {
				copy_data(s);
			};
			cstring(std::string_view s) {
				copy_data(s);
			};
			~cstring() {
				clear();
			}

			// https://en.cppreference.com/w/cpp/language/rule_of_three.html#Rule_of_five

			cstring(const cstring &src) {
				clear();
				copy_data(src);
			}
			cstring(cstring &&src) noexcept
			: _data(std::exchange(src._data, nullptr))
			{}

			cstring& operator =(const cstring &src) {
				if (this != &src) {
					clear();
					copy_data(src);
				}
				return *this;
			}
			cstring& operator =(cstring &&src) noexcept {
				std::swap(_data, src._data);
				return *this;
			}

		public:
			bool empty() const noexcept {
				return _data[0] == '\0';
			}
			size_t length() const noexcept {
				return ::strlen(_data);
			}

			const char *get() const noexcept {
				if (!_data)
					return "";
				return _data;
			}
			const char *c_str() const noexcept {
				if (!_data)
					return "";
				return _data;
			}
			std::string_view view() const noexcept {
				if (!_data)
					return {""};
				return {_data, length()};
			}

			char *data() {
				if (_data == nullptr) {
					throw std::logic_error("param::cstring::data(): attempt to use NULL string for write-access: forbidden/crash prevention.");
				}
				return _data;
			}

			void clear(void) noexcept {
				::free((void *)_data);
				_data = nullptr;
			}
		private:
			inline void copy_data(std::string_view s) {
				size_t l = s.length();
				_data = (char *)::malloc(l + 1);
				if (_data == nullptr) {
					throw std::bad_alloc();
				}

				if (s.data()) {
					memcpy(_data, s.data(), l);
					_data[l] = 0;
				} else {
					_data[0] = 0;
				}
			};
			inline void copy_data(const char *s) {
				if (!s)
					s = "";
				_data = ::strdup(s);
				if (_data == nullptr) {
					throw std::bad_alloc();
				}
			}
			inline void copy_data(const cstring &s) {
				copy_data(s.get());
			}

		private:
			char *_data;
		};

#if 0
		int main(void)
		{
			cstring x("abc");
			return 0;
		}
#endif
	}   // namespace

}   // namespace

#endif
