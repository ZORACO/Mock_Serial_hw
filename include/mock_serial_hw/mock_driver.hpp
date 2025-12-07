#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <mutex>
#include "mock_serial_hw/mock_driver.hpp"
#include <cmath>
#include <iostream>

namespace mock_serial_hw
{

class MockDriver
{
public:
  // You can change the default port string if you want
  explicit MockDriver(const std::string & port = "/dev/mock_serial");

  bool connect();
  void disconnect();
  bool is_connected() const;

  // Public API used by the hardware interface
  bool write_position(double p);
  bool read_position(double & p);

private:
  // --- Protocol constants ---
  static constexpr uint8_t HEADER             = 0xFF;
  static constexpr uint8_t CMD_WRITE_POSITION = 0x01;
  static constexpr uint8_t CMD_READ_POSITION  = 0x02;

  // --- Connection / state ---
  std::string port_;
  bool connected_ {false};

  // Simulated motor state
  double position_ {0.0};
  double target_position_ {0.0};

  // Simulated TX/RX buffers
  std::vector<uint8_t> tx_buffer_;
  std::vector<uint8_t> rx_buffer_;

  // Thread safety (not strictly needed here but good style)
  std::mutex m_;

  // --- Internal helpers implementing the "byte protocol" ---
  std::vector<uint8_t> build_write_packet(double position);
  std::vector<uint8_t> build_read_packet();
  bool parse_position_response(const std::vector<uint8_t> & packet, double & pos);
  void simulate_serial_communication();
  uint8_t calculate_checksum(const std::vector<uint8_t> & data, size_t start, size_t len);
};

}  // namespace mock_serial_hw
