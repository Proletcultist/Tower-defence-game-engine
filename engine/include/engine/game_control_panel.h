#pragma once

#include <functional>

namespace engine {
class GameControlPanel {
public:
  explicit GameControlPanel(std::function<void(double)> changeGameSpeed,
                            std::function<void()> startNextWave = {});

  void enableNextWaveButton() noexcept;
  void disableNextWaveButton() noexcept;
  void selectNextWaveHandler() const;
  void setGameSpeed(double multiplier) const;
  void updateSpeedDisplay(double multiplier) noexcept;

  bool handleInput() const;
  void draw() const;

private:
  std::function<void(double)> changeGameSpeed_;
  std::function<void()> startNextWave_;
  double selectedSpeed_ = 1.0;
  bool nextWaveButtonEnabled_ = false;
};
} // namespace engine
