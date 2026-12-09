#pragma once
#include "core/typedefs.h"
class String;

class ObjectID;

enum ErrorHandlerType {
	ERR_HANDLER_ERROR,
	ERR_HANDLER_WARNING,
	ERR_HANDLER_SCRIPT,
	ERR_HANDLER_SHADER,
};

constexpr const char* _error_handler_type_string(ErrorHandlerType p_type) {
	switch (p_type) {
	case ERR_HANDLER_ERROR:
		return "ERROR";
	case ERR_HANDLER_WARNING:
		return "WARNING";
	case ERR_HANDLER_SCRIPT:
		return "ERROR SCRIPT";
	case ERR_HANDLER_SHADER:
		return "ERROR SHADER";
	}
	return "UNKNOWN ERROR";
}

// Pointer to the error handler printing function. Reassign to any function to have errors printed.
// Parameters: userdata, function, file, line, error, explanation, type.
typedef void (*ErrorHandlerFunc)(void*, const char*, const char*, int p_line, const char*, const char*, bool p_editor_notify, ErrorHandlerType p_type);

struct ErrorHandlerList {
	ErrorHandlerFunc errfunc = nullptr;
	void* userdata = nullptr;
	ErrorHandlerList* next = nullptr;
};

void add_error_handler(ErrorHandlerList* p_handler);
void remove_error_handler(const ErrorHandlerList* p_handler);

_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const char* p_error, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const String& p_error, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const char* p_error, const char* p_message, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const String& p_error, const char* p_message, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const char* p_error, const String& p_message, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_error(const char* p_function, const char* p_file, int p_line, const String& p_error, const String& p_message, bool p_editor_notify = false, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
void _err_print_error_asap(const String& p_error, ErrorHandlerType p_type = ERR_HANDLER_ERROR);
_NO_INLINE_ void _err_print_index_error(const char* p_function, const char* p_file, int p_line, int64_t p_index, int64_t p_size, const char* p_size_str, const char* p_message = "", bool p_editor_notify = false, bool p_fatal = false);
_NO_INLINE_ void _err_print_index_error(const char* p_function, const char* p_file, int p_line, int64_t p_index, int64_t p_size, const char* p_size_str, const String& p_message, bool p_editor_notify = false, bool p_fatal = false);
_NO_INLINE_ void _err_flush_stdout();

void _physics_interpolation_warning(const char* p_function, const char* p_file, int p_line, ObjectID p_id, const char* p_warn_string);
#ifdef __GNUC__
#define FUNCTION_STR __FUNCTION__
#else
#define FUNCTION_STR __FUNCTION__
#endif

#if defined(_MSC_VER) && !defined(__clang__)
#define GENERATE_TRAP() __debugbreak();
#else
#define GENERATE_TRAP() __builtin_trap();
#endif

/**
* Error macros.
* WARNING: There macros work in the opposite way to assert().
* 
*/
#define RETURN_IF_ERROR(m_exp) \
	if (Error _err_propagate_error = (m_exp); unlikely(_err_propagate_error != OK))	{	\
		static_assert(std::is_same_v<std::decay_t<decltype(m_exp)>, Error>, "RETURN_IF_ERROR expects an Error-returning expression");	\
		return _err_propagate_error;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX(m_index, m_size)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) {	\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size));	\
		return;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX_MSG(m_index, m_size, m_msg)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) {	\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg);	\
		return;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX_EDMSG(m_index, m_size, m_msg)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size)))	{	\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, true);	\
		return;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX_V(m_index, m_size, m_retval)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) {\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size));\
		return m_retval;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX_V_MSG(m_index, m_size, m_retval, m_msg)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) {\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg);	\
		return m_retval;	\
	} else \
		((void)0)

#define ERR_FAIL_INDEX_V_EDMSG(m_index, m_size, m_retval, m_msg)	\
	if (unlikely((m_index) < 0 || (m_index) >= (m_size)))	{	\
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, true);	\
		return m_retval;\
	} else \
		((void)0)

#define CRASH_BAD_INDEX(m_index, m_size) \
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), "", false, true); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)

#define CRASH_BAD_INDEX_MSG(m_index, m_size, m_msg) \
	if (unlikely((m_index) < 0 || (m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, false, true); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX(m_index, m_size) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size)); \
		return; \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX_MSG(m_index, m_size, m_msg) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg); \
		return; \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX_EDMSG(m_index, m_size, m_msg) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, true); \
		return; \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX_V(m_index, m_size, m_retval) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size)); \
		return m_retval; \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX_V_MSG(m_index, m_size, m_retval, m_msg) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg); \
		return m_retval; \
	} else \
		((void)0)

#define ERR_FAIL_UNSIGNED_INDEX_V_EDMSG(m_index, m_size, m_retval, m_msg) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, true); \
		return m_retval; \
	} else \
		((void)0)
#define CRASH_BAD_UNSIGNED_INDEX(m_index, m_size) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), "", false, true); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)

#define CRASH_BAD_UNSIGNED_INDEX_MSG(m_index, m_size, m_msg) \
	if (unlikely((m_index) >= (m_size))) { \
		_err_print_index_error(FUNCTION_STR, __FILE__, __LINE__, m_index, m_size, _STR(m_index), _STR(m_size), m_msg, false, true); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)

#define ERR_FAIL_NULL(m_param)	\
	if (unlikely(m_param == nullptr))	{\
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null.");	\
		return;	\
	} else \
		((void)0)

#define ERR_FAIL_NULL_MSG(m_param, m_msg)\
	if (unlikely(m_param == nullptr))	{	\
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null.", m_msg);	\
		return;	\
	} else \
		((void)0)

#define ERR_FAIL_NULL_EDMSG(m_param, m_msg) \
	if (unlikely(m_param == nullptr)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null.", m_msg, true); \
		return; \
	} else \
		((void)0)

#define ERR_FAIL_NULL_V(m_param, m_retval) \
	if (unlikely(m_param == nullptr)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null."); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_NULL_V_MSG(m_param, m_retval, m_msg) \
	if (unlikely(m_param == nullptr)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null.", m_msg); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_NULL_V_EDMSG(m_param, m_retval, m_msg) \
	if (unlikely(m_param == nullptr)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Parameter \"" _STR(m_param) "\" is null.", m_msg, true); \
		return m_retval; \
	} else \
		((void)0)

#define ERR_FAIL_COND(m_cond) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true."); \
		return; \
	} else \
		((void)0)

#define ERR_FAIL_COND_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true.", m_msg); \
		return; \
	} else \
		((void)0)
#define ERR_FAIL_COND_EDMSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true.", m_msg, true); \
		return; \
	} else \
		((void)0)
#define ERR_FAIL_COND_V(m_cond, m_retval) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Returning: " _STR(m_retval)); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_COND_V_MSG(m_cond, m_retval, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Returning: " _STR(m_retval), m_msg); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_COND_V_EDMSG(m_cond, m_retval, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Returning: " _STR(m_retval), m_msg, true); \
		return m_retval; \
	} else \
		((void)0)

#define ERR_CONTINUE(m_cond) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Continuing."); \
		continue; \
	} else \
		((void)0)
#define ERR_CONTINUE_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Continuing.", m_msg); \
		continue; \
	} else \
		((void)0)

#define ERR_CONTINUE_EDMSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Continuing.", m_msg, true); \
		continue; \
	} else \
		((void)0)
#define ERR_BREAK(m_cond) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Breaking."); \
		break; \
	} else \
		((void)0)
#define ERR_BREAK_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Breaking.", m_msg); \
		break; \
	} else \
		((void)0)
#define ERR_BREAK_EDMSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Condition \"" _STR(m_cond) "\" is true. Breaking.", m_msg, true); \
		break; \
	} else \
		((void)0)
#define CRASH_COND(m_cond) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "FATAL: Condition \"" _STR(m_cond) "\" is true."); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)
#define CRASH_COND_MSG(m_cond, m_msg) \
	if (unlikely(m_cond)) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "FATAL: Condition \"" _STR(m_cond) "\" is true.", m_msg); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)
#define ERR_FAIL() \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed."); \
		return; \
	} else \
		((void)0)
#define ERR_FAIL_MSG(m_msg) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed.", m_msg); \
		return; \
	} else \
		((void)0)
#define ERR_FAIL_EDMSG(m_msg) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed.", m_msg, true); \
		return; \
	} else \
		((void)0)
#define ERR_FAIL_V(m_retval) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed. Returning: " _STR(m_retval)); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_V_MSG(m_retval, m_msg) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed. Returning: " _STR(m_retval), m_msg); \
		return m_retval; \
	} else \
		((void)0)
#define ERR_FAIL_V_EDMSG(m_retval, m_msg) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "Method/function failed. Returning: " _STR(m_retval), m_msg, true); \
		return m_retval; \
	} else \
		((void)0)

#define ERR_PRINT(m_msg) \
	_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg)

#define ERR_PRINT_ONCE(m_msg) \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg); \
		} \
	} else \
		((void)0)

#define ERR_PRINT_ONCE_ED(m_msg) \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg, true); \
		} \
	} else \
		((void)0)

#define WARN_PRINT(m_msg) \
	_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg, false, ERR_HANDLER_WARNING)
#define WARN_PRINT_ED(m_msg) \
	_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg, true, ERR_HANDLER_WARNING)
#define WARN_PRINT_ONCE(m_msg) \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg, false, ERR_HANDLER_WARNING); \
		} \
	} else \
		((void)0)
#define WARN_PRINT_ONCE_ED(m_msg) \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, m_msg, true, ERR_HANDLER_WARNING); \
		} \
	} else \
		((void)0)
#define WARN_VERBOSE(m_msg) \
	{ \
		if (is_print_verbose_enabled()) { \
			WARN_PRINT(m_msg); \
		} \
	}
#define WARN_DEPRECATED \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "This method has been deprecated and will be removed in the future.", false, ERR_HANDLER_WARNING); \
		} \
	} else \
		((void)0)
#define WARN_DEPRECATED_MSG(m_msg) \
	if (true) { \
		static bool warning_shown = false; \
		if (unlikely(!warning_shown)) { \
			warning_shown = true; \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "This method has been deprecated and will be removed in the future.", m_msg, false, ERR_HANDLER_WARNING); \
		} \
	} else \
		((void)0)
#define CRASH_NOW() \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "FATAL: Method/function failed."); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)
#define CRASH_NOW_MSG(m_msg) \
	if (true) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "FATAL: Method/function failed.", m_msg); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)
#ifdef DEV_ENABLED
#define DEV_ASSERT(m_cond) \
	if (unlikely(!(m_cond))) { \
		_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "FATAL: DEV_ASSERT failed  \"" _STR(m_cond) "\" is false."); \
		_err_flush_stdout(); \
		GENERATE_TRAP(); \
	} else \
		((void)0)
#else
#define DEV_ASSERT(m_cond)
#endif

#ifdef DEV_ENABLED
#define DEV_CHECK_ONCE(m_cond) \
	if (true) { \
		static bool first_print = true; \
		if (first_print && unlikely(!(m_cond))) { \
			_err_print_error(FUNCTION_STR, __FILE__, __LINE__, "DEV_CHECK_ONCE failed  \"" _STR(m_cond) "\" is false."); \
			first_print = false; \
		} \
	} else \
		((void)0)
#else
#define DEV_CHECK_ONCE(m_cond)
#endif

#define PHYSICS_INTERPOLATION_NODE_WARNING(m_object_id, m_string) \
	_physics_interpolation_warning(FUNCTION_STR, __FILE__, __LINE__, m_object_id, m_string)

#define PHYSICS_INTERPOLATION_WARNING(m_string) \
	_physics_interpolation_warning(FUNCTION_STR, __FILE__, __LINE__, ObjectID((uint64_t)UINT64_MAX), m_string)