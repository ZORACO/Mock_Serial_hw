#include "mock_serial_hw/mock_serial_system.hpp"

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace mock_serial_hw
{

hardware_interface::CallbackReturn MockSerialSystem::on_init(
  const hardware_interface::HardwareInfo & info)
{
  // Let the base class store info_ etc.
  auto ret = SystemInterface::on_init(info);
  if (ret != hardware_interface::CallbackReturn::SUCCESS) {
    return ret;
  }

  if (info_.joints.size() != 1) {
    RCLCPP_ERROR(rclcpp::get_logger("MockSerialSystem"),
      "Expected exactly 1 joint, got %zu", info_.joints.size());
    return hardware_interface::CallbackReturn::ERROR;
  }

  hw_positions_.assign(info_.joints.size(), 0.0);
  hw_commands_.assign(info_.joints.size(), 0.0);

  return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> MockSerialSystem::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> state_interfaces;

  // Single joint, position state
  state_interfaces.emplace_back(
    hardware_interface::StateInterface(
      info_.joints[0].name,
      hardware_interface::HW_IF_POSITION,
      &hw_positions_[0]));

  return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> MockSerialSystem::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> command_interfaces;

  // Single joint, position command
  command_interfaces.emplace_back(
    hardware_interface::CommandInterface(
      info_.joints[0].name,
      hardware_interface::HW_IF_POSITION,
      &hw_commands_[0]));

  return command_interfaces;
}

hardware_interface::CallbackReturn MockSerialSystem::on_configure(
  const rclcpp_lifecycle::State &)
{
  driver_.connect();
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn MockSerialSystem::on_activate(
  const rclcpp_lifecycle::State &)
{
  // Sync command with current position
  double pos = 0.0;
  driver_.read_position(pos);
  hw_positions_[0] = pos;
  hw_commands_[0]  = pos;
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn MockSerialSystem::on_deactivate(
  const rclcpp_lifecycle::State &)
{
  driver_.disconnect();
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::return_type MockSerialSystem::read(
  const rclcpp::Time &, const rclcpp::Duration &)
{
  double pos = 0.0;
  driver_.read_position(pos);
  hw_positions_[0] = pos;
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type MockSerialSystem::write(
  const rclcpp::Time &, const rclcpp::Duration &)
{
  driver_.write_position(hw_commands_[0]);
  return hardware_interface::return_type::OK;
}

}  // namespace mock_serial_hw

PLUGINLIB_EXPORT_CLASS(
  mock_serial_hw::MockSerialSystem,
  hardware_interface::SystemInterface)