/**
 * @file Logger.cpp
 * @brief Implementation of Logger class methods.
 */

#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>

Logger::Logger(const std::string& logFilePath)
    : m_logFilePath(logFilePath) {
    ensureDirectoryExists();
    m_logStream.open(m_logFilePath, std::ios::out | std::ios::app);
    if (!m_logStream.is_open()) {
        std::cerr << "[Logger Error] Failed to open log file at: " << m_logFilePath << std::endl;
    }
}

Logger::~Logger() {
    if (m_logStream.is_open()) {
        m_logStream.close();
    }
}

void Logger::ensureDirectoryExists() {
    try {
        std::filesystem::path path(m_logFilePath);
        if (path.has_parent_path()) {
            std::filesystem::create_directories(path.parent_path());
        }
    } catch (const std::exception& e) {
        std::cerr << "[Logger Exception] Error creating log directory: " << e.what() << std::endl;
    }
}

std::string Logger::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTm{};

#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&localTm, &nowTime);
#else
    localtime_r(&nowTime, &localTm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Logger::logCommand(const std::string& command, bool success, const std::string& details) {
    if (!m_logStream.is_open()) {
        return;
    }

    std::string timestamp = getCurrentTimestamp();
    std::string statusStr = success ? "Success" : "Failed";

    m_logStream << "========================================\n"
                << "Date & Time: " << timestamp << "\n"
                << "Command:     " << command << "\n"
                << "Status:      " << statusStr << "\n";
    
    if (!details.empty()) {
        m_logStream << "Details:     " << details << "\n";
    }
    
    m_logStream << "========================================\n\n";
    m_logStream.flush();
}

std::string Logger::getLogFilePath() const {
    return m_logFilePath;
}
