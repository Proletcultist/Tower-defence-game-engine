#pragma once

#include <cstdint>

namespace engine {
struct Effect {
    double range = 0.0;
    uint32_t duration = 0;
    double rate = 0.0;

    virtual ~Effect() = 0;
};

inline Effect::~Effect() = default;

struct Damage : Effect {
    uint32_t damage = 0;
};

struct Poisoning : Effect {
    uint32_t damage = 0;
    uint32_t poisoningDuration = 0;
    uint32_t poisoningRate = 0;
};

struct Slowness : Effect {
    double multiplier = 1.0;
    uint32_t slownessDuration = 0;
};

struct EffectInstance {
    const Effect *effect = nullptr;
    double remainingTime = 0.0;
    double tickTimer = 0.0;
};
} // namespace engine
