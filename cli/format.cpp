#include "format.h"
#include <string>
#include <vector>

const auto linePref = "|";
const auto header2Pref = "*";

std::string formatHeader1(std::string line)
{
    return std::format("\033[1m{}\033[0m", line);
}

std::string formatHeader2(std::string line)
{
    return std::format("{} {}", header2Pref, line);
}

std::string formatLine(std::string line)
{
    return std::format("{} {}", linePref, line);
}

void printLine(const std::string &line)
{
    // TODO: Wrap at last right word boundary before terminal width
    std::cout << line << '\n';
}

void printTrace(const std::vector<std::string> &traceLines)
{
    for (const auto &line : traceLines)
    {
        printLine(formatLine(line));
    }
}
