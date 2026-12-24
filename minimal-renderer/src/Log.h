#pragma once
#include <format>
#include <string>
#include <string_view>

/**
 * Logging to the console, a log file and an in-app window. Entries below log_level are dropped.
 */
namespace Log {
    enum class Level {
        TRACE,
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        CRITICAL,
    };

    struct Group {
        std::string_view group_name;
    };

    inline constexpr Group k_log_general{.group_name = "General"};

    struct Entry {
        Level level = Level::INFO;
        Group group = k_log_general;
        std::string message;
    };

    constexpr const char *ToString(const Level level) {
        switch (level) {
            case Level::TRACE: return "TRACE";
            case Level::INFO: return "INFO";
            case Level::DEBUG: return "DEBUG";
            case Level::WARNING: return "WARNING";
            case Level::ERROR: return "ERROR";
            case Level::CRITICAL: return "CRITICAL";
            default: return "UNKNOWN";
        }
    }

    inline Level log_level = Level::TRACE;

    void Add(const Entry& entry);

    inline void Add(Level level, const Group& group, const std::string& message) {
        Add(Entry{.level = level, .group = group, .message = message});
    }
    inline void Add(Level level, const std::string& message) {
        Add(Entry{.level = level, .group = k_log_general, .message = message});
    }

    template<class... Args>
    void Add(Level level, const Group& group, std::format_string<Args...> fmt, Args&&... args) {
        if (level < log_level) return;
        Add(level, group, std::format(fmt, std::forward<Args>(args)...));
    }

    template<class... Args>
    void Add(Level level, std::format_string<Args...> fmt, Args &&... args) {
        if (level < log_level) return;
        Add(level, k_log_general, std::format(fmt, std::forward<Args>(args)...));
    }

    void Draw();

    void Clear();
}
