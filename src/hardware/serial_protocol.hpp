#ifndef SERIAL_PROTOCOL_HPP
#define SERIAL_PROTOCOL_HPP

#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <deque>
#include <yaml-cpp/yaml.h>
#include "core/utils/angle_solver.hpp" // For enums if needed

// Enums could be defined here or in a shared header
enum class ControlMode { SETUP = 0xCCCC, RECORD_ANGLE = 0xFFFF, REQUEST_TRANS = 0xBBBB };
enum class ShootMode { NO_FIRE = 0x0000, SINGLE_FIRE = 0x0100, BURST_FIRE = 0x0200 };
enum class TaskMode { NO_TASK = 0x00, SMALL_BUFF = 0x01, BIG_BUFF = 0x02, AUTO_SHOOT = 0x03 };
enum class GimbalMode { PATROL_AROUND = 0x01, PATROL_ARMOR_0 = 0x02, PATROL_ARMOR_1 = 0x03, SERVO_MODE = 0x04 };
enum class ErrorCode { SYSTEM_ERROR = 1, OJBK = 0, PORT_OCCUPIED = -1, READ_WRITE_ERROR = -2, CORRUPTED_FRAME = -3, TIME_OUT = -4 };

struct FeedbackData {
    uint8_t frame_seq;
    TaskMode task_mode;
    uint8_t bullet_speed;
    uint8_t rail_pos;
    uint8_t shot_armor;
    uint16_t remain_hp;
    uint8_t reserved[11];
};

/**
 * @brief Handles serial communication with the gimbal controller.
 */
class SerialProtocol {
public:
    SerialProtocol(const YAML::Node& config);
    ~SerialProtocol();

    bool connect();
    void disconnect();

    /**
     * @brief Sends a command packet with desired yaw and pitch angles.
     * @param yawAngle Desired yaw angle in degrees.
     * @param pitchAngle Desired pitch angle in degrees.
     * @return ErrorCode indicating success/failure.
     */
    ErrorCode sendYawPitchCmd(double yawAngle, double pitchAngle, ShootMode shootMode = ShootMode::NO_FIRE, GimbalMode gimbalMode = GimbalMode::SERVO_MODE);

    /**
     * @brief Gets the most recently received feedback data.
     * @return FeedbackData struct or nullptr if none available.
     */
    std::shared_ptr<FeedbackData> getLatestFeedback();

private:
    std::string port_;
    int baudrate_;
    std::atomic<bool> running_;
    std::thread rxThread_;
    std::mutex txMutex_;
    std::mutex rxBufferMutex_;
    std::deque<std::shared_ptr<FeedbackData>> rxBuffer_;
    uint8_t frameSeqCounter_;

    // Placeholder for actual serial library handle (e.g., boost::asio::serial_port, libserial::SerialPort)
    void* serialHandle_; 

    void receiveLoop();
    std::vector<uint8_t> packControlFrame(double pitchDev, double yawDev, ShootMode shootMode, GimbalMode gimbalMode);
    std::shared_ptr<FeedbackData> parseFeedbackFrame(const std::vector<uint8_t>& rawData);
};

#endif // SERIAL_PROTOCOL_HPP
