
#ifndef JL_LAMBDACALCULUS_LOGGER_H
#define JL_LAMBDACALCULUS_LOGGER_H

#include <functional>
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

  private:
    std::vector<LogLine> _lines;
};

#endif // INCLUDEhelpersLoggerLogger.h_
