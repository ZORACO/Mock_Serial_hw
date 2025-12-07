#include "mock_serial_hw/mock_driver.hpp"

#include <cmath>
#include <cstring>

namespace mock_serial_hw
{

MockDriver::MockDriver(const std::string & port)
: port_(port)
{
}

bool MockDriver::connect()
{
  connected_ = true;
  return true;
}

void MockDriver::disconnect()
{
  connected_ = false;
}

bool MockDriver::is_connected() const
{
  return connected_;
}

bool MockDriver::write_position(double p)
{
  if (!connected_) {
    return false;
  }

  std::lock_guard<std::mutex> lock(m_);

  tx_buffer_ = build_write_packet(p);
  simulate_serial_communication();

  return true;
}

bool MockDriver::read_position(double & p)
{
  if (!connected_) {
    return false;
  }

  std::lock_guard<std::mutex> lock(m_);

  tx_buffer_ = build_read_packet();
  simulate_serial_communication();

  if (!parse_position_response(rx_buffer_, p)) {
    return false;
  }

  return true;
}


// =======================
// PACKET BUILD FUNCTIONS
// =======================

std::vector<uint8_t> MockDriver::build_write_packet(double position)
{
  float fpos = static_cast<float>(position);
  uint8_t bytes[4];
  std::memcpy(bytes, &fpos, 4);

  std::vector<uint8_t> packet;
  packet.push_back(HEADER);
  packet.push_back(CMD_WRITE_POSITION);
  packet.push_back(4);  // data length

  for (int i = 0; i < 4; i++) {
    packet.push_back(bytes[i]);
  }

  uint8_t cksum = calculate_checksum(packet, 0, packet.size());
  packet.push_back(cksum);

  return packet;
}

std::vector<uint8_t> MockDriver::build_read_packet()
{
  std::vector<uint8_t> packet;
  packet.push_back(HEADER);
  packet.push_back(CMD_READ_POSITION);
  packet.push_back(0);  // no data

  uint8_t cksum = calculate_checksum(packet, 0, packet.size());
  packet.push_back(cksum);

  return packet;
}


// =======================
// PACKET PARSER
// =======================

bool MockDriver::parse_position_response(const std::vector<uint8_t> & packet, double & pos)
{
  if (packet.size() < 7) {
    return false;
  }

  if (packet[0] != HEADER || packet[1] != CMD_READ_POSITION) {
    return false;
  }

  uint8_t len = packet[2];
  if (len != 4) {
    return false;
  }

  uint8_t expected_checksum = calculate_checksum(packet, 0, 3 + len);
  if (expected_checksum != packet[3 + len]) {
    return false;
  }

  float fpos;
  std::memcpy(&fpos, &packet[3], 4);
  pos = static_cast<double>(fpos);

  return true;
}


// =======================
// SERIAL SIMULATION
// =======================

void MockDriver::simulate_serial_communication()
{
  if (tx_buffer_.empty()) {
    return;
  }

  uint8_t cmd = tx_buffer_[1];

  if (cmd == CMD_WRITE_POSITION) {
    float fpos;
    std::memcpy(&fpos, &tx_buffer_[3], 4);
    target_position_ = static_cast<double>(fpos);
  }
  else if (cmd == CMD_READ_POSITION) {
    double step = 0.02;
    double diff = target_position_ - position_;

    if (std::fabs(diff) > step) {
      position_ += step * (diff > 0 ? 1 : -1);
    } else {
      position_ = target_position_;
    }

    float fpos = static_cast<float>(position_);
    uint8_t bytes[4];
    std::memcpy(bytes, &fpos, 4);

    rx_buffer_.clear();
    rx_buffer_.push_back(HEADER);
    rx_buffer_.push_back(CMD_READ_POSITION);
    rx_buffer_.push_back(4);

    for (int i = 0; i < 4; i++) {
      rx_buffer_.push_back(bytes[i]);
    }

    uint8_t cksum = calculate_checksum(rx_buffer_, 0, rx_buffer_.size());
    rx_buffer_.push_back(cksum);
  }
}


// =======================
// CHECKSUM
// =======================

uint8_t MockDriver::calculate_checksum(const std::vector<uint8_t> & data,
                                       size_t start,
                                       size_t len)
{
  uint8_t cksum = 0;
  for (size_t i = start; i < len; ++i) {
    cksum ^= data[i];
  }
  return cksum;
}

}  // namespace mock_serial_hw
