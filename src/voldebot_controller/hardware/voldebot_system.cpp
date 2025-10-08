#include "voldebot_controller/voldebot_system.hpp"

#include <chrono>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"

namespace voldebot_controller{
    hardware_interface::CallbackReturn VoldebotControllerHardware::on_init(
    const hardware_interface::HardwareInfo & info){
        if (hardware_interface::SystemInterface::on_init(info) != hardware_interface::CallbackReturn::SUCCESS){
            return hardware_interface::CallbackReturn::ERROR;
        }

        cfg.left_wheel_name = info_.hardware_parameters["left_wheel_name"];
        cfg.right_wheel_name = info_.hardware_parameters["right_wheel_name"];
        cfg.device = info_.hardware_parameters["device"];
        cfg.baud_rate = std::stoi(info_.hardware_parameters["baud_rate"]);
        cfg.timeout_ms = std::stoi(info_.hardware_parameters["timeout_ms"]);

        if (info_.hardware_parameters.count("pid_p") > 0){
            cfg.pid_p = std::stof(info_.hardware_parameters["pid_p"]);
            cfg.pid_i = std::stof(info_.hardware_parameters["pid_i"]);
            cfg.pid_d = std::stof(info_.hardware_parameters["pid_d"]);
        }
        else{
            RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "PID values not supplied, using defaults.");
        }

        left_wheel.name  = cfg.left_wheel_name;
        right_wheel.name = cfg.right_wheel_name;

        for (const hardware_interface::ComponentInfo & joint : info_.joints){
            if (joint.command_interfaces.size() != 1){
                RCLCPP_FATAL(
                rclcpp::get_logger("VoldebotControllerHardware"),
                "Joint '%s' has %zu command interfaces found. 1 expected.", joint.name.c_str(),
                joint.command_interfaces.size());
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.command_interfaces[0].name != hardware_interface::HW_IF_VELOCITY){
                RCLCPP_FATAL(
                rclcpp::get_logger("VoldebotControllerHardware"),
                "Joint '%s' have %s command interfaces found. '%s' expected.", joint.name.c_str(),
                joint.command_interfaces[0].name.c_str(), hardware_interface::HW_IF_VELOCITY);
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.state_interfaces.size() != 2){
                RCLCPP_FATAL(
                rclcpp::get_logger("VoldebotControllerHardware"),
                "Joint '%s' has %zu state interface. 2 expected.", joint.name.c_str(),
                joint.state_interfaces.size());
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.state_interfaces[0].name != hardware_interface::HW_IF_POSITION){
                RCLCPP_FATAL(
                rclcpp::get_logger("VoldebotControllerHardware"),
                "Joint '%s' have '%s' as first state interface. '%s' expected.", joint.name.c_str(),
                joint.state_interfaces[0].name.c_str(), hardware_interface::HW_IF_POSITION);
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.state_interfaces[1].name != hardware_interface::HW_IF_VELOCITY){
                RCLCPP_FATAL(
                rclcpp::get_logger("VoldebotControllerHardware"),
                "Joint '%s' have '%s' as second state interface. '%s' expected.", joint.name.c_str(),
                joint.state_interfaces[1].name.c_str(), hardware_interface::HW_IF_VELOCITY);
                return hardware_interface::CallbackReturn::ERROR;
            }
        }

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    std::vector<hardware_interface::StateInterface> VoldebotControllerHardware::export_state_interfaces(){
        std::vector<hardware_interface::StateInterface> state_interfaces;

        state_interfaces.emplace_back(hardware_interface::StateInterface(
        left_wheel.name, hardware_interface::HW_IF_POSITION, &left_wheel.pos));
        state_interfaces.emplace_back(hardware_interface::StateInterface(
        left_wheel.name, hardware_interface::HW_IF_VELOCITY, &left_wheel.vel));

        state_interfaces.emplace_back(hardware_interface::StateInterface(
        right_wheel.name, hardware_interface::HW_IF_POSITION, &right_wheel.pos));
        state_interfaces.emplace_back(hardware_interface::StateInterface(
        right_wheel.name, hardware_interface::HW_IF_VELOCITY, &right_wheel.vel));

        return state_interfaces;
    }

    std::vector<hardware_interface::CommandInterface> VoldebotControllerHardware::export_command_interfaces(){
        std::vector<hardware_interface::CommandInterface> command_interfaces;

        command_interfaces.emplace_back(hardware_interface::CommandInterface(
        left_wheel.name, hardware_interface::HW_IF_VELOCITY, &left_wheel.cmd));

        command_interfaces.emplace_back(hardware_interface::CommandInterface(
        right_wheel.name, hardware_interface::HW_IF_VELOCITY, &right_wheel.cmd));

        return command_interfaces;
    }

    hardware_interface::CallbackReturn VoldebotControllerHardware::on_configure(
    const rclcpp_lifecycle::State & /*previous_state*/){
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Configuring ...please wait...");
        if (comms.connected()){
            comms.disconnect();
        }
        comms.connect(cfg.device, cfg.baud_rate, cfg.timeout_ms);
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Successfully configured!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn VoldebotControllerHardware::on_cleanup(
    const rclcpp_lifecycle::State & /*previous_state*/){
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Cleaning up ...please wait...");
        if (comms.connected()){
            comms.disconnect();
        }
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Successfully cleaned up!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }


    hardware_interface::CallbackReturn VoldebotControllerHardware::on_activate(
    const rclcpp_lifecycle::State & /*previous_state*/){
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Activating ...please wait...");
        if (!comms.connected()){
            return hardware_interface::CallbackReturn::ERROR;
        }
        if (cfg.pid_p > 0){
            comms.set_pid_values(cfg.pid_p,cfg.pid_i,cfg.pid_d);
        }
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Successfully activated!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn VoldebotControllerHardware::on_deactivate(
    const rclcpp_lifecycle::State & /*previous_state*/){
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Deactivating ...please wait...");
        RCLCPP_INFO(rclcpp::get_logger("VoldebotControllerHardware"), "Successfully deactivated!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::return_type VoldebotControllerHardware::read(
    const rclcpp::Time & /*time*/, const rclcpp::Duration & period){
        if (!comms.connected()){
            return hardware_interface::return_type::ERROR;
        }

        comms.read_position_values(left_wheel.pos, right_wheel.pos);
        comms.read_velocity_values(left_wheel.vel, right_wheel.vel);

        return hardware_interface::return_type::OK;
    }

    hardware_interface::return_type voldebot_controller ::VoldebotControllerHardware::write(
    const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/){
        if (!comms.connected()){
            return hardware_interface::return_type::ERROR;
        }

        comms.set_motor_values(left_wheel.cmd, right_wheel.cmd);
        return hardware_interface::return_type::OK;
    }

}

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(voldebot_controller::VoldebotControllerHardware, hardware_interface::SystemInterface)
