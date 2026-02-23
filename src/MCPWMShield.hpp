#ifndef SRC_MCPWMSHIELD_HPP
#define SRC_MCPWMSHIELD_HPP

#include <Arduino.h>
#include <esp_log.h>
#include <esp_timer.h>
#include <driver/mcpwm.h>

enum class Direction : uint8_t {
  kForward,       // both motors with positive values
  kBackward,      // both motors with negative values
  kLeft,          // left motor negative, right motor positive
  kRight,         // left motor positive, right motor negative
  kBackwardLeft,  // left motor slow, right motor negative
  kBackwardRight  // left motor negative, right motor slow
};

enum class Speed : uint8_t {
  kStop,
  kVerySlow,
  kSlow,
  kNormal,
  kFast,
  kVeryFast
};

struct Motor {
  uint8_t left_pin;
  uint8_t right_pin;
  uint8_t enable_pin;
  mcpwm_unit_t unit;
  mcpwm_timer_t timer;
  mcpwm_io_signals_t left_pin_signal;
  mcpwm_io_signals_t right_pin_signal;
};

class MCPWMShield {
  private:
    Motor motor_a, motor_b;
    Direction cur_direction;
    Speed cur_speed;
    mcpwm_config_t global_config;

  public:
    MCPWMShield(Motor &motor_a, Motor &motor_b, mcpwm_config_t &global_config);
    inline Direction get_cur_direction();
    void SetDirection(Direction d);
    void SetSpeed(Speed s);
    void SetSpeedAndDirection(Speed s, Direction d);
    void SetSpeedsValues(int16_t motor_a_speed, int16_t motor_b_speed);
};

#endif