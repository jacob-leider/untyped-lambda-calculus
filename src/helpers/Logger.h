
#ifndef JL_LAMBDACALCULUS_LOGGER_H
#define JL_LAMBDACALCULUS_LOGGER_H

#include <functional>
#include <optional>
#include <string>
class Logger
{
  public:
    Logger() = default;
    Logger(Logger &&) = default;
    Logger(const Logger &) = default;
    Logger &operator=(Logger &&) = default;
    Logger &operator=(const Logger &) = default;
    ~Logger() = default;

    struct LogLine
    {
        std::string plainText;
    };

    void Log(std::string line)
    {
        Log({
            .plainText = std::move(line),
        });
    }

    void Log(const LogLine &logLine) { _lines.push_back(logLine); }

    const std::vector<LogLine> &GetLogLines() const { return _lines; }

    // Declutterer
    // TODO: Perhaps instead of this, we could just pass in a logger setting
    // that tells the logger whether or not to log the line. This could also be
    // extended to levels of verbositiy.
    static void MaybeLogLine(std::optional<Logger> &maybeLogger,
                             std::string line)
    {
        if (maybeLogger.has_value())
        {
            maybeLogger.value().Log(line);
        }
    }

  private:
    std::vector<LogLine> _lines;
};

#endif // INCLUDEhelpersLoggerLogger.h_
