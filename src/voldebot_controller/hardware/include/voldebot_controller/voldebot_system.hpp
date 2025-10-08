#ifndef VOLDEBOT_SYSTEM_HPP_
#define VOLDEBOT_SYSTEM_HPP_

#include <memory>
#include <string>
#include <vector>
#include <cmath>

#include "hardware_interface/handle.hpp"
#include "hardware_interface/hardware_info.hpp"
#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/clock.hpp"
#include "rclcpp/duration.hpp"
#include "rclcpp/macros.hpp"
#include "rclcpp/time.hpp"
#include "rclcpp_lifecycle/node_interfaces/lifecycle_node_interface.hpp"
#include "rclcpp_lifecycle/state.hpp"
#include "voldebot_controller/visibility_control.h"

#include "voldebot_controller/hardware_serial_driver.hpp"

namespace voldebot_controller{
class VoldebotControllerHardware : public hardware_interface::SystemInterface{

struct Config{
    std::string left_wheel_name = "";
    std::string right_wheel_name = "";
    std::string device = "";
    int baud_rate = 0;
    int timeout_ms = 0;
    float pid_p = 0;
    float pid_d = 0;
    float pid_i = 0;
};

struct Wheel{
    std::string name = "";
    double cmd = 0;
    double pos = 0;
    double vel = 0;
};

public:
    RCLCPP_SHARED_PTR_DEFINITIONS(VoldebotControllerHardware)

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    std::vector<hardware_interface::StateInterface> export_state_interfaces() override;

    VOLDEBOT_CONTROLLER_PUBLIC
    std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::CallbackReturn on_cleanup(const rclcpp_lifecycle::State & previous_state) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period) override;

    VOLDEBOT_CONTROLLER_PUBLIC
    hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
    ControllerComms comms;
    Config cfg;
    Wheel left_wheel;
    Wheel right_wheel;
};
}

#endif
