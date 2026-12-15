#pragma once

#include "../src/lex/Token.h"
#include "../src/parse/LambdaTerm.h"

#include <memory>
#include <optional>
#include <string>
#include <vector>

struct TraceFlags
{
    int lex = 0;
    int parse = 0;
    int reduce = 0;
};

struct CommandLineArgs
{
    int verbose = 0;
    int strict = 0;
    int performDeBruijnReduction = 0;
    int getInputFromFile = 0;
    const char *inputFilepath = nullptr;
    TraceFlags traceFlags = {};
};

struct ProgramState
{
    CommandLineArgs commandLineArgs = {};
    std::string rawInput = std::string("");
    std::optional<std::vector<Token>> tokens = {std::nullopt};
    // All members whose types are derived from `Term` will hold a span that may
    // point at `tokens`. These members are declared declared AFTER `tokens` so
    // that all references to `tokens` are cleared before `tokens` is destroyed.
    std::unique_ptr<LambdaTerm> parsedTerm = nullptr;
    std::unique_ptr<LambdaTerm> dbiTerm = nullptr;
};
