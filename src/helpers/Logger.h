
#ifndef JL_LAMBDACALCULUS_LOGGER_H
#define JL_LAMBDACALCULUS_LOGGER_H

#include <cstdint>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct LoggerOptions
{
    int minLineNumberPadWidth;
    bool indentOnFunctionEntry;
};

class Logger
{
  public:
    enum LoggerVerbosity : uint8_t
    {
        Loud,
        Quiet,
        Silent,
    };

    static LoggerOptions defaultOpts()
    {
        const LoggerOptions defaultOptsVal = {
            .minLineNumberPadWidth = 5,
            .indentOnFunctionEntry = true,
        };

        return defaultOptsVal;
    }

    Logger(LoggerVerbosity verbosity, LoggerOptions opts = defaultOpts());
    Logger(Logger &&) = default;
    Logger(const Logger &) = default;
    Logger &operator=(Logger &&) = default;
    Logger &operator=(const Logger &) = default;
    ~Logger() = default;

    enum LogLineType : uint8_t
    {
        FunctionEntry,
        FunctionExit,
        Default,
    };

    struct LogLine
    {
        std::string plainText;
        LogLineType logType;
    };

    // TODO: Add status as a parameter (e.g. LogExitFailure or LogExit(...,
    // LogStatus))

    void Log(const LogLine &logLine);

    void Log(std::string line);
    void LogEntry(std::string line);
    void LogExit(std::string line);

    const std::vector<LogLine> &GetLogLines() const;

    std::vector<std::string> PrettyPrintLogs() const;

  private:
    std::vector<LogLine> _lines;
    LoggerVerbosity _verbositiy;
    LoggerOptions _opts;
};

#endif // INCLUDEhelpersLoggerLogger.h_
