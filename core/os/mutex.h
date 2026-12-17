#pragma once
#include "core/typedefs.h"

#ifdef MINGW_ENABLED
#define MING_STDTHREAD_REDUNDANCY_WARNING
#include <thirdparty/mingw-std-threads/mingw.mutex.h>
#define THREADING_NAMESPACE mingw_stdthread
#else
#include <mutex>
#define THREADING_NAMESPACE std
#endif

#ifdef THREADS_ENABLED

template <typename MutexT>
class MutexLock;
template <typename StdMutexT>
class MutexImpl {
	friend class MutexLock<MutexImpl<StdMutexT>>;
	using StdMutexType = StdMutexT;
	mutable StdMutexT mutex;
public:
	_ALWAYS_INLINE_ void lock() const {
		mutex.lock();
	}
	_ALWAYS_INLINE_ void unlock() const {
		mutex.unlock();
	}
	_ALWAYS_INLINE_ bool try_lock() const {
		return mutex.try_lock();
	}
};

template <typename MutexT>
class [[nodiscard]] MutexLock {
	mutable THREADING_NAMESPACE::unique_lock<typename MutexT::StdMutexType> lock;
public:
	explicit MutexLock(const MutexT& p_mutex) :
		lock(p_mutex.mutex) {}

	template <typename T = MutexT>
	_ALWAYS_INLINE_ THREADING_NAMESPACE::unique_lock<THREADING_NAMESPACE::mutex>& _get_lock(
		typename std::enable_if<std::is_same<T, THREADING_NAMESPACE::mutex>::value>* = nullptr) const {
		return lock;
	}

	_ALWAYS_INLINE_ void temp_relock() const {
		lock.lock();
	}
	_ALWAYS_INLINE_ void temp_unlock() const {
		lock.unlock();
	}
};

using Mutex = MutexImpl<THREADING_NAMESPACE::recursive_mutex>;
using BinaryMutex = MutexImpl<THREADING_NAMESPACE::mutex>;

extern template class MutexImpl<THREADING_NAMESPACE::recursive_mutex>;
extern template class MutexImpl<THREADING_NAMESPACE::mutex>;
extern template class MutexLock<MutexImpl<THREADING_NAMESPACE::recursive_mutex>>;
extern template class MutexLock<MutexImpl<THREADING_NAMESPACE::mutex>>;
#else

class MutexImpl {
	mutable THREADING_NAMESPACE::mutex mutex;
public:
	void lock() const {}
	void unlock() const {}
	bool try_lock() const { return  true; }
};

template <typename MutexT>
class [[nodiscard]] MutexLock {
public:
	MutexLock(const MutexT &p_mutex) {}
	void temp_relock() const {}
	void temp_unlock() const {}
};

using Mutex = MutexImpl;
using BinaryMutex = MutexImpl;
#endif