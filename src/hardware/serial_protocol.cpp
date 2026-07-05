#include "hardware/serial_protocol.hpp"
#include "core/utils/config_loader.hpp"
#include "core/utils/logger.hpp"
#include <cstring> // For memcpy

// You need to include the actual serial library headers here
// e.g., #include <boost/asio.hpp> or #include <serial/serial.h>
// For this example, I'll use placeholders and assume a generic interface.

SerialProtocol::SerialProtocol(const YAML::Node& config) {
    port_ = ConfigLoader::getValue<std::string>(config["hardware"], "serial_port", "/dev/ttyUSB0");
    baudrate_ = ConfigLoader::getValue<int>(config["hardware"], "serial_baudrate", 460800);
    running_ = false;
    frameSeqCounter_ = 0;
    serialHandle_ = nullptr; // Initialize placeholder
}

SerialProtocol::~SerialProtocol() {
    disconnect();
}

bool SerialProtocol::connect() {
    // --- PLACEHOLDER: Replace with actual serial library code ---
    // boost::asio::io_service io;
    // boost::asio::serial_port port(io, port_);
    // port.set_option(boost::asio::serial_port_base::baud_rate(baudrate_));
    // serialHandle_ = &port; // This is pseudocode

    // For now, just simulate opening
    Logger::info("Connecting to serial port: " + port_ + " at " + std::to_string(baudrate_) + " baud.");
    // Implement actual connection logic here
    bool success = true; // Placeholder
    if (success) {
        running_ = true;
        rxThread_ = std::thread(&SerialProtocol::receiveLoop, this);
        Logger::info("Serial connected successfully.");
        return true;
    } else {
        Logger::error("Failed to connect to serial port.");
        return false;
    }
    // ---
}

void SerialProtocol::disconnect() {
    running_ = false;
    if (rxThread_.joinable()) {
        rxThread_.join();
    }
    // Close actual serial port handle here
    // if (serialHandle_) { /* close */ }
    Logger::info("Serial port disconnected.");
}

std::vector<uint8_t> SerialProtocol::packControlFrame(double pitchDev, double yawDev, ShootMode shootMode, GimbalMode gimbalMode) {
    uint8_t startByte = 0xAA;
    uint8_t endByte = 0xFA;
    uint8_t frameSeq = frameSeqCounter_++;
    uint16_t shootModeInt = static_cast<uint16_t>(shootMode);
    uint8_t gimbalModeInt = static_cast<uint8_t>(gimbalMode);

    // Payload: Frame Seq (1B) + Shoot Mode (2B) + Pitch Dev (4B) + Yaw Dev (4B) + Gimbal Mode (1B)
    std::vector<uint8_t> payload(12);
    payload[0] = frameSeq;
    memcpy(payload.data() + 1, &shootModeInt, sizeof(shootModeInt));
    memcpy(payload.data() + 3, &pitchDev, sizeof(pitchDev));
    memcpy(payload.data() + 7, &yawDev, sizeof(yawDev));
    payload[11] = gimbalModeInt;

    std::vector<uint8_t> frame;
    frame.push_back(startByte);
    frame.insert(frame.end(), payload.begin(), payload.end());
    frame.push_back(endByte);

    return frame;
}

std::shared_ptr<FeedbackData> SerialProtocol::parseFeedbackFrame(const std::vector<uint8_t>& rawData) {
    if (rawData.size() != 20) return nullptr; // Expected size is 20 bytes

    uint8_t startByte = rawData[0];
    uint8_t endByte = rawData[19];
    if (startByte != 0xAA || endByte != 0xFA) return nullptr; // Check sync bytes

    auto data = std::make_shared<FeedbackData>();
    data->frame_seq = rawData[1];
    data->task_mode = static_cast<TaskMode>(rawData[2]);
    data->bullet_speed = rawData[3];
    data->rail_pos = rawData[4];
    data->shot_armor = rawData[5];
    memcpy(&data->remain_hp, rawData.data() + 6, sizeof(data->remain_hp));
    memcpy(data->reserved, rawData.data() + 8, 11);

    return data;
}

void SerialProtocol::receiveLoop() {
    std::vector<uint8_t> buffer;
    while (running_) {
        // --- PLACEHOLDER: Replace with actual read logic ---
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // Simulate reading delay
        // int bytesAvailable = /* check serial port */;
        // if (bytesAvailable > 0) {
        //     std::vector<uint8_t> chunk(bytesAvailable);
        //     int bytesRead = /* read from serial port */;
        //     if (bytesRead > 0) {
        //         buffer.insert(buffer.end(), chunk.begin(), chunk.begin() + bytesRead);
        //         // Parse buffer for frames...
        //     }
        // }
        // ---

        // --- Simplified parsing logic (placeholder) ---
        // Find start byte (0xAA)
        auto startIt = std::find(buffer.begin(), buffer.end(), 0xAA);
        if (startIt != buffer.end()) {
            ptrdiff_t startIdx = std::distance(buffer.begin(), startIt);
            if (buffer.size() - startIdx >= 20) { // Check if we have enough for a full frame
                std::vector<uint8_t> potentialFrame(buffer.begin() + startIdx, buffer.begin() + startIdx + 20);
                auto parsedData = parseFeedbackFrame(potentialFrame);
                if (parsedData) {
                    std::lock_guard<std::mutex> lock(rxBufferMutex_);
                    rxBuffer_.push_back(parsedData);
                    // Keep remaining data in buffer for next iteration
                    buffer.erase(buffer.begin(), buffer.begin() + startIdx + 20);
                } else {
                    buffer.erase(buffer.begin()); // Corrupted, remove start byte and try again
                }
            }
        }
        // ---
    }
}

ErrorCode SerialProtocol::sendYawPitchCmd(double yawAngle, double pitchAngle, ShootMode shootMode, GimbalMode gimbalMode) {
    if (!running_) {
        Logger::warning("Serial port not running, cannot send command.");
        return ErrorCode::SYSTEM_ERROR;
    }

    std::vector<uint8_t> frame = packControlFrame(pitchAngle, yawAngle, shootMode, gimbalMode);

    std::lock_guard<std::mutex> lock(txMutex_);
    // --- PLACEHOLDER: Replace with actual write logic ---
    // int bytesWritten = /* write to serial port */;
    // if (bytesWritten != frame.size()) {
    //     return ErrorCode::READ_WRITE_ERROR;
    // }
    // ---
    Logger::debug("Sent frame (simulated): " + std::to_string(frame.size()) + " bytes.");
    return ErrorCode::OJBK; // Placeholder
}

std::shared_ptr<FeedbackData> SerialProtocol::getLatestFeedback() {
    std::lock_guard<std::mutex> lock(rxBufferMutex_);
    if (!rxBuffer_.empty()) {
        auto latest = rxBuffer_.back();
        rxBuffer_.pop_back(); // Or keep it and just return a copy/reference if needed
        return latest;
    }
    return nullptr;
}
