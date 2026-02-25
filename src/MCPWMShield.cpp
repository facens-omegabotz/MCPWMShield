#include <MCPWMShield.hpp>
#include <unordered_map>
#include <vector>
#include <tuple>

using std::unordered_map, std::pair, std::make_pair;

// i wonder if this is a good idea...
// Should I use structs instead of pairs? Or better yet, should I use this mess of an unordered_map?
unordered_map<Direction, unordered_map<Speed, pair<int16_t, int16_t>>> directions_speeds = {
  {Direction::kBackward, {
    {Speed::kVerySlow, make_pair(-50, -50)},
    {Speed::kSlow, make_pair(-100, -100)},
    {Speed::kNormal, make_pair(-150, -150)},
    {Speed::kFast, make_pair(-190, -190)},
    {Speed::kVeryFast, make_pair(-255, -255)},
  }},
  {Direction::kBackwardLeft, {
    {Speed::kVerySlow, make_pair(-30, -60)},
    {Speed::kSlow, make_pair(-50, -100)},
    {Speed::kNormal, make_pair(-75, -150)},
    {Speed::kFast, make_pair(-95, -190)},
    {Speed::kVeryFast, make_pair(-128, -255)},
  }},
  {Direction::kBackwardRight, {
    {Speed::kVerySlow, make_pair(-60, -30)},
    {Speed::kSlow, make_pair(-100, -50)},
    {Speed::kNormal, make_pair(-150, -75)},
    {Speed::kFast, make_pair(-190, -95)},
    {Speed::kVeryFast, make_pair(-255, -128)},
  }},
  {Direction::kForward, {
    {Speed::kVerySlow, make_pair(50, 50)},
    {Speed::kSlow, make_pair(100, 100)},
    {Speed::kNormal, make_pair(150, 150)},
    {Speed::kFast, make_pair(190, 190)},
    {Speed::kVeryFast, make_pair(255, 255)},
  }},
  {Direction::kLeft, {
    {Speed::kVerySlow, make_pair(-50, 50)},
    {Speed::kSlow, make_pair(-100, 100)},
    {Speed::kNormal, make_pair(-150, 150)},
    {Speed::kFast, make_pair(-190, 190)},
    {Speed::kVeryFast, make_pair(-255, 255)},
  }},
  {Direction::kRight, {
    {Speed::kVerySlow, make_pair(50, -50)},
    {Speed::kSlow, make_pair(100, -100)},
    {Speed::kNormal, make_pair(150, -150)},
    {Speed::kFast, make_pair(190, -190)},
    {Speed::kVeryFast, make_pair(255, -255)},
  }},
};

MCPWMShield::MCPWMShield(Motor &motor_a, Motor &motor_b, mcpwm_config_t &global_config){
  this->global_config = global_config;
  this->motor_a = motor_a;
  this->motor_b = motor_b;
  this->cur_direction = Direction::kForward;  
}

void MCPWMShield::Init(){
  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_a.unit, motor_a.left_pin_signal, motor_a.left_pin));
  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_a.unit, motor_a.right_pin_signal, motor_a.right_pin));

  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_b.unit, motor_b.left_pin_signal, motor_b.left_pin));
  ESP_ERROR_CHECK(mcpwm_gpio_init(motor_b.unit, motor_b.right_pin_signal, motor_b.right_pin));

  mcpwm_init(motor_a.unit, motor_a.timer, &global_config);
  mcpwm_init(motor_b.unit, motor_b.timer, &global_config);
}

inline Direction MCPWMShield::get_cur_direction() { return cur_direction; }

void MCPWMShield::SetSpeedAndDirection(Speed s, Direction d){
  cur_speed = s;
  cur_direction = d;
  SetSpeedsValues();
}

void MCPWMShield::SetSpeedsValues(pair<int16_t, int16_t> motor_speeds){
  motor_a.speed = motor_speeds.first;
  motor_b.speed = motor_speeds.second;

  // pwm funny business goes here...
}

void MCPWMShield::SetSpeedsValues(){
  motor_a.speed = directions_speeds.at(cur_direction).at(cur_speed).first;
  motor_b.speed = directions_speeds.at(cur_direction).at(cur_speed).second;

  // pwm funny business goes here...
}