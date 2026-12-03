#include "../src/helpers/Flags.h"
#include "../src/lex/Lexer.h"
#include "../src/parse/LambdaTerm.h"

#include <fstream>
#include <getopt.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <string>
#include <vector>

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

    auto tokensMaybe = tokenize(input, lexFlags);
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

int main(int argc, char **argv)
{
    // +-----------------------------------------------------------------------+
    // |                             ARG PARSE                                 |
    // +-----------------------------------------------------------------------+

    // Defaults
    bool verbose = false;
    int port = 8080;
    bool runAllCases = false;

    if (argc < 2)
    {
        // Expects one input: a string
        std::cout << "Usage: ./main <expr>\n";
        return 1;
    }

    const std::array<option, 3> long_opts = {
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = nullptr,
            .val = 'v',
        },
        option{
            .name = "port",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = 'p',
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "vp:", long_opts.data(), nullptr)) !=
           -1)
    {
        switch (opt)
        {
        case 'v':
            verbose = true;
            break;
        case 'p':
            port = std::stoi(optarg);
            break; // optarg holds the value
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

    std::cout << std::filesystem::current_path() << '\n';

    auto casesFileStream = std::ifstream("./tests/cases.json");
    nlohmann::json cases = nlohmann::json::parse(casesFileStream);

    std::vector<int> casesToRun;

    if (!positional_args.empty())
    {
        // Requires a positional arg unless we allow "--file/-f" in the future
        for (int i = 0; i < cases.size(); i++)
        {
            casesToRun.push_back(i);
        }
    }

    // TODO:

    for (int caseId : casesToRun)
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
