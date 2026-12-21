#pragma once

#include <algorithm>

namespace libgamerepo::entity::subtype {
class Ability;
}

namespace engine {
struct DamageType;

class EngineAbility {
  public:
    static constexpr float damageTargetRadius = 32.0f;

    EngineAbility(const libgamerepo::entity::subtype::Ability &type,
                  double cooldown, const DamageType *damageType = nullptr)
        : type_(&type), damageType_(damageType), cooldown_(cooldown) {}

    const libgamerepo::entity::subtype::Ability &getType() const noexcept {
        return *type_;
    }
    const DamageType *getDamageType() const noexcept { return damageType_; }
    bool isReady() const noexcept { return cooldownTimer_ <= 0.0; }
    void startCooldown() noexcept { cooldownTimer_ = cooldown_; }
    double getCooldownTimer() const noexcept { return cooldownTimer_; }

    void updateCooldown(double deltaTime) noexcept {
        cooldownTimer_ = std::max(0.0, cooldownTimer_ - deltaTime);
    }

  private:
    const libgamerepo::entity::subtype::Ability *type_;
    const DamageType *damageType_;
    double cooldown_;
    double cooldownTimer_ = 0.0;
};
}
