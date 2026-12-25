#pragma once

namespace team20 {

// Smoothstep easing: s(u) = u^2 (3 - 2u); s'(0) = s'(1) = 0 (soft start and stop).
inline float smoothstep(float u) {
    if (u < 0.0f) u = 0.0f;
    if (u > 1.0f) u = 1.0f;
    return u * u * (3.0f - 2.0f * u);
}

// A value that eases from its current state to a target. A new target set in
// the middle of a motion starts from the current value, so nothing jumps.
class EasedValue {
public:
    explicit EasedValue(float initial = 0.0f) { reset(initial); }

    void setTarget(float target, float now, float duration) {
        from_ = valueAt(now);
        to_ = target;
        start_ = now;
        duration_ = duration;
    }

    float valueAt(float now) const {
        if (duration_ <= 0.0f) return to_;
        return from_ + (to_ - from_) * smoothstep((now - start_) / duration_);
    }

    void reset(float value) {
        from_ = value;
        to_ = value;
        start_ = 0.0f;
        duration_ = 0.0f;
    }

    float target() const { return to_; }

private:
    float from_ = 0.0f;
    float to_ = 0.0f;
    float start_ = 0.0f;
    float duration_ = 0.0f;
};

}  // namespace team20