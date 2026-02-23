#include <MCPWMShield.hpp>
#include <unordered_map>
#include <vector>
#include <tuple>

using std::unordered_map, std::tuple, std::make_tuple;

// i wonder if this is a good idea...
unordered_map<Direction, unordered_map<Speed, tuple<int, int>>> directions_speeds = {
  {Direction::kBackward, {
    {Speed::kVerySlow, make_tuple(-50, -50)},
    {Speed::kSlow, make_tuple(-100, -100)},
    {Speed::kNormal, make_tuple(-150, -150)},
    {Speed::kFast, make_tuple(-190, -190)},
    {Speed::kVeryFast, make_tuple(-255, -255)},
  }}
};

MCPWMShield::MCPWMShield(Motor &motor_a, Motor &motor_b, mcpwm_config_t &global_config){
  this->global_config = global_config;
  this->motor_a = motor_a;
  this->motor_b = motor_b;
  this->cur_direction = Direction::kForward;

  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_a.unit, motor_a.left_pin_signal, motor_a.left_pin));
  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_a.unit, motor_a.right_pin_signal, motor_a.right_pin));

  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_b.unit, motor_b.left_pin_signal, motor_b.left_pin));
  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_b.unit, motor_b.right_pin_signal, motor_b.right_pin));

  mcpwm_init(motor_a.unit, motor_a.timer, &global_config);
  mcpwm_init(motor_b.unit, motor_b.timer, &global_config);
}

inline Direction MCPWMShield::get_cur_direction() { return cur_direction; }

void SetSpeed(Speed s, Direction d){

}
