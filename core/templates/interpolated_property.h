#pragma once

struct Vector2;

namespace InterpolatedPropertyFuncs {
float lerp(float p_a, float p_b, float p_fraction);
double lerp(double p_a, double p_b, double p_fraction);
Vector2 lerp(const Vector2 &p_a, const Vector2 &p_b, float p_fraction);
}

template <class T>
class InterpolatedProperty {
  // Only needs interpolating / updating the servers when
  // curr and prev are different.
  bool _needs_interpolating = false;
  bool _server_state = false;

  T _interpolated;
  T curr;
  T prev;
public:
  
  // FTI depends on the constant flow between current values
  // and stored previous values. These should be updated both
  // on each tick, and also on resets.
  void pump() {
    curr = prev;
    _need_interpolating = false;
    _server_stale = true;
  }

  void reset() {pump();}
  void set_interpolated_value(const T& p_val) {
    _interpolated = p_val;
  }
  const T& interpolated() const {return _interpolated;}

  // Returns true if an update to the server is needed.
  bool interpolate(float p_interpolation_fraction) {
    if (_needs_interpolating) {
      _interpolated = InterpolatedPropertyFuncs::lerp(prev, curr, p_interpolation_fraction);
      return true;
    }
    if (_server_stale) {
      _interpolated = curr;
      _server_stale = false;
      return true;
    }
    return false;
  }

  operator T() const {
    return curr;
  }
  bool operator==(const T& p_o) const {
    return p_o == curr;
  }
  bool operator!=(const T& p_o) const {
    return p_o != curr;
  }
  InterpolatedProperty &operator=(T p_val) {
    curr = p_val;
    _interpolated = p_val;
    _need_interpolating = true;
    return *this;
  }
  InterpolatedProperty(T p_val) {
    curr = p_val;
    _interpolated = p_val;
    pump();
  }
  InterpolatedProperty() {
    _interpolated = T{};
    curr = T{};
    prev = T{};
  }
};
