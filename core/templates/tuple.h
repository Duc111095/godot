#pragma once

#include "core/typedefs.h"

template <typename... Types>
struct Tuple;

template <>
struct Tuple<> {};

template <typename T, typename... Rest>
struct Tuple<T, Rest...> : Tuple<Rest...> {
  T value;
  Tuple() = default;
  template <typename F, typename...R>
  _FORCE_INLINE_ Tuple(F &&p_first, R&&...p_rest) :
     Tuple<Rest...>(std::forward<R>(p_rest)...),
     value(std::forward<F>(p_first)) {}
};

// Tuple is zero-constructible if and only if all constrainted types are zero-constructible.
template <typename... Types>
struct is_zero_constructible<Tuple<Types...>> : std::conjunction<is_zero_constructible<Types>...> {};
template <size_t I, typename Tuple>
struct TupleGet;

template <typename First, typename... Rest>
struct TupleGet<0, Tuple<First, Rest...>> {
  _FORCE_INLINE_ static First &tuple_get(Tuple<First, Rest...>& p_tuple) {
    return p_tuple.value;
  }
};

// Rationale for using auto here is that the alternative is writing a
// helper struct to create an otherwise useless type, we would have to write
// a second recursive template chain like: TupleGetType<I, Tuple<First, Rest...>>::type
// just to recover the type in the most baroque way possible.
template <size_t I, typename First, typename... Rest>
struct TupleGet<I, Tuple<First, Rest...>> {
  _FORCE_INLINE_ static auto &tuple_get(Tuple<First, Rest...> &p_tuple) {
    return TupleGet<I - 1, Tuple<Rest...>>::tuple_get(static_cast<Tuple<Rest...>&>(p_tuple));
  }
};

template <size_t I, typename... Types>
_FORCE_INLINE_ auto& tuple_get(Tuple<Types...>& p_tuple) {
  return TupleGet<I, Tuple<Types...>>::tuple_get(p_tuple);
}

template <size_t I, typename... Types>
_FORCE_INLINE_ const auto& tuple_get(const Tuple<Types...> &p_tuple) {
  return TupleGet<I, Tuple<Types...>>::tuple_get(p_tuple);
}

