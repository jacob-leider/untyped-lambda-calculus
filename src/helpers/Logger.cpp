#include "Logger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>
#include <vector>

Logger::Logger(LoggerVerbosity verbosity, LoggerOptions opts)
    : _verbositiy(verbosity), _opts(opts)
{
}

void Logger::LogEntry(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = FunctionEntry,
    });
}

void Logger::LogExit(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = FunctionExit,
    });
}

void Logger::Log(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = Default,
    });
}

void Logger::Log(const LogLine &logLine)
{
    if (_verbositiy == Silent)
    {
        return;
    }

    _lines.push_back(logLine);
}

const std::vector<Logger::LogLine> &Logger::GetLogLines() const
{
    return _lines;
}

std::vector<std::string> Logger::PrettyPrintLogs() const
{
    std::vector<std::string> outputLines;

    size_t tabCount = 0;
    int lineCount = 0;

    auto padWidth =
        std::max(_opts.minLineNumberPadWidth,
                 static_cast<int>(!_lines.empty() ? log10(_lines.size()) + 1
                                                  : 1 /* log10(0) == -inf */));

    for (const auto &logLine : GetLogLines())
    {
        std::string lineNumber =
            std::format("{:<{}}", std::format("{}.", lineCount), padWidth);

        std::string spaces = _opts.indentOnFunctionEntry
                                 ? std::string(2 * tabCount, ' ')
                                 : std::string("");

        std::string line = std::format("{}{}{}",
                                       lineNumber,         // line number
                                       spaces,             // tabs
                                       logLine.plainText); // log line

        outputLines.push_back(line);

        if (logLine.logType == FunctionEntry)
        {
            tabCount++;
        }
        else if (logLine.logType == FunctionExit)
        {
            // TODO: Maybe throw an error here or print some kind of
            // warning if `tabCount == 0`.
            if (tabCount != 0)
            {
                tabCount--;
            }
        }
        else
        {
            // Same tab level
        }

        lineCount++;
    }

    return outputLines;
}
