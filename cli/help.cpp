#include "help.h"

constexpr auto programName = "./main";

std::vector<std::string> usageText()
{
    return {
        std::format("Usage: {} <expr>", programName),
        std::format("       {} -f <path>", programName),
    };
}
