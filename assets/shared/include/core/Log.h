#pragma once

// Small logger copied into every generated project.
//
// Call core::LogInfo / LogWarn / LogError from anywhere. Messages go to stdout
// or, for errors, stderr. A mutex keeps lines intact if you later log from
// more than one thread. Extend this file if you want file output or levels
// you can switch off; the rest of the starter includes this header on purpose
// so there is one obvious place to do that.

#include <chrono>
#include <ctime>
#include <iostream>
#include <mutex>
#include <string_view>

namespace core {

enum class LogLevel { Info, Warn, Error };

inline void Log(LogLevel level, std::string_view message) {
  static std::mutex mutex;
  std::lock_guard<std::mutex> lock(mutex);

  const char* tag = "info";
  std::ostream* out = &std::cout;
  if (level == LogLevel::Warn) {
    tag = "warn";
  } else if (level == LogLevel::Error) {
    tag = "error";
    out = &std::cerr;
  }

  const std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
  std::tm local{};
#if defined(_WIN32)
  localtime_s(&local, &now);
#else
  localtime_r(&now, &local);
#endif
  char stamp[16] = {};
  if (std::strftime(stamp, sizeof(stamp), "%H:%M:%S", &local) == 0) {
    stamp[0] = '\0';
  }

  *out << "[" << stamp << "] [" << tag << "] " << message << '\n';
}

inline void LogInfo(std::string_view message) { Log(LogLevel::Info, message); }
inline void LogWarn(std::string_view message) { Log(LogLevel::Warn, message); }
inline void LogError(std::string_view message) { Log(LogLevel::Error, message); }

}  // namespace core
