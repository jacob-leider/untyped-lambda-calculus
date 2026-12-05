#include "../src/helpers/Flags.h"
#include "../src/lex/Lexer.h"
#include "../src/parse/LambdaTerm.h"

#include <fstream>
#include <getopt.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

auto untypedLambdaCalculusTokenSpec()
{
    return std::vector<TokenInfo>{
        {
            .pattern = "[a-z]+",
            .name = "var",
        },
        {
            .pattern = "λ",
            .name = "lambda",
        },
        {
            .pattern = "\\.",
            .name = "dot",
        },
        {
            .pattern = "\\(",
            .name = "lparen",
        },
        {
            .pattern = "\\)",
            .name = "rparen",
        },
        {
            .pattern = " ",
            .name = "space",
        },
    };
}

int runCase(int caseId, auto cases)
{
    std::cout << "Case " << caseId << '\n';
    std::cout << std::string(12, '-') << '\n';

    // +-----------------------------------------------------------------------+
    // |                           TOKENIZATION                                |
    // +-----------------------------------------------------------------------+

    // TODO: Update `strict` and `verbose` from the case
    auto testCase = cases[caseId];
    std::cout << "testcase: " << testCase << '\n';
    auto testCaseFlags = testCase["flags"];
    std::cout << "testcase flags: " << testCaseFlags << '\n';
    auto input = (std::string)testCase["input"];
    bool strict = testCaseFlags.contains("strict");
    bool verbose = testCaseFlags.contains("verbose");

    Flags lexFlags;
    if (strict)
    {
        lexFlags.Set(AppendEndToken);
    }

    // TODO: This should be a parameter to `runCase`.
    Lexer lexer(untypedLambdaCalculusTokenSpec());

    auto tokensMaybe = lexer.Tokenize(input, lexFlags);
    if (!tokensMaybe.has_value())
    {
        std::cout << "Lexer failure. Fucking idiot\n";
        return 1;
    }

    const auto &tokens = std::span<Token>(tokensMaybe.value());

    if (verbose)
    {
        std::cout << "Lexer output: ";
        for (const auto &token : tokens)
        {
            std::cout << std::string(token) << ' ';
        }
        std::cout << '\n';
    }

    // +-----------------------------------------------------------------------+
    // |                              PARSING                                  |
    // +-----------------------------------------------------------------------+

    Flags parseFlags;
    if (strict)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger;

    auto term = LambdaTerm::FromTokens(tokens, logger, parseFlags);

    // +-----------------------------------------------------------------------+
    // |                              RESULTS                                  |
    // +-----------------------------------------------------------------------+
    if (!term.has_value())
    {

        std::cout << "Parsing failed. Terrible job\n";
        return 1;
    }

    std::cout << "Parsed successfully!\n";
    if (verbose)
    {
        int tabCount = 0;

        std::cout << "Trace:\n";
        for (const auto &logLine : logger.GetLogLines())
        {
            std::string line = logLine.plainText;
            std::cout << std::string(2 * tabCount, ' ') << line << '\n';

            if (logLine.plainText.find("enter") != std::string::npos)
            {
                tabCount++;
            }
            else
            {
                tabCount--;
            }
        }
    }

    return 0;
}

std::optional<std::vector<int>>
getCasesToRunFromPositionalArgs(const std::vector<std::string> &positional_args,
                                int numCasesAvailable)
{
    std::vector<int> casesToRun;
    if (positional_args.empty())
    {
        // Default to all cases
        for (int index = 0; index < numCasesAvailable; index++)
        {
            casesToRun.push_back(index);
        }
    }
    else
    {
        for (const std::string &arg : positional_args)
        {
            try
            {
                int index = std::stoi(arg);
                casesToRun.push_back(index);
            }
            catch (std::invalid_argument e)
            {
                std::cout << "Invalid argument \"" << arg
                          << "\": must be a positive integer\n";
                return {std::nullopt};
            }
        }
    }

    return casesToRun;
}

int main(int argc, char **argv)
{
    // +-----------------------------------------------------------------------+
    // |                             ARG PARSE                                 |
    // +-----------------------------------------------------------------------+

    // Defaults
    bool verbose = false;

    const std::array<option, 2> long_opts = {
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = nullptr,
            .val = 'v',
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "v", long_opts.data(), nullptr)) !=
           -1)
    {
        switch (opt)
        {
        case 'v':
            verbose = true;
            break;
        default:
            return 1; // Prints automatic error message
        }
    }

    // Collect positional applicands starting at optind
    std::vector<std::string> positional_args;
    for (int i = optind; i < argc; ++i)
    {
        positional_args.emplace_back(argv[i]);
    }

    if (verbose)
    {
        std::cout << "- Test cases live in " << std::filesystem::current_path()
                  << '\n';
    }

    auto casesFileStream = std::ifstream("./tests/cases.json");
    nlohmann::json cases = nlohmann::json::parse(casesFileStream);

    // TODO:
    auto casesToRun =
        getCasesToRunFromPositionalArgs(positional_args, cases.size());

    if (!casesToRun.has_value())
    {
        // getCasesToRunFromPositionalArgs already printed an error message
        return 1;
    }

    if (verbose)
    {
        std::cout << "- Selected test cases:";
        bool first = true;
        for (int caseId : casesToRun.value())
        {
            if (first)
            {
                // Do first-iteration stuff here
                std::cout << ' ' << caseId;
                first = false;
            }
            else
            {
                std::cout << ", " << caseId;
                // Do non-first iteration stuff here
            }
        }
        std::cout << '\n';
    }

    for (int caseId : casesToRun.value())
    {
        if (runCase(caseId, cases) != 0)
        {
            // Test runner error: abort
            std::cout << "Test runner error - aborting\n";
            return 1;
        }
    }

    return 0;
}
