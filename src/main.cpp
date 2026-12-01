#include "lex/Lexer.h"
#include <cstddef>
#include <getopt.h>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#include "parse/LambdaTerm.h"

int main(int argc, char **argv)
{
    // +-----------------------------------------------------------------------+
    // |                             ARG PARSE                                 |
    // +-----------------------------------------------------------------------+

    // Defaults
    bool verbose = false;
    bool mustConsumeEntireString = false;
    int port = 8080;

    if (argc < 2)
    {
        // Expects one input: a string
        std::cout << "Usage: ./main <expr>\n";
        return 1;
    }

    const std::array<option, 4> long_opts = {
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
        option{
            .name = "strict",
            .has_arg = no_argument,
            .flag = nullptr,
            .val = 's', // TODO: Don't use 's' for this
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "vp:s", long_opts.data(), nullptr)) !=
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
        case 's':
            mustConsumeEntireString = true;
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

    if (positional_args.empty())
    {
        // Requires a positional arg unless we allow "--file/-f" in the future
        return 1;
    }

    std::string input(positional_args[0]);

    // +-----------------------------------------------------------------------+
    // |                           TOKENIZATION                                |
    // +-----------------------------------------------------------------------+

    auto tokensMaybe = tokenize(input);
    if (!tokensMaybe.has_value())
    {
        std::cout << "Lexer failure. Fucking idiot\n";
        return 1;
    }

    const auto &tokens = std::span<Token>(tokensMaybe.value());

    // +-----------------------------------------------------------------------+
    // |                              PARSING                                  |
    // +-----------------------------------------------------------------------+

    ParseFlags flags;
    if (mustConsumeEntireString)
    {
        flags.Set(MustConsumeAllTokens);
    }

    ParseLogger logger;

    auto term = LambdaTerm::FromTokens(tokens, logger, flags);

    // +-----------------------------------------------------------------------+
    // |                              RESULTS                                  |
    // +-----------------------------------------------------------------------+

    if (term.has_value())
    {
        std::cout << "Parsed successfully!\n";
        std::cout << "--------------------\n";
        for (auto logLine : logger.GetLogLines())
        {
            std::string line = logLine.plainText;
            auto metadata = logLine.metadata;
            std::cout << '\t' << line << std::endl;
        }
    }
    else
    {
        std::cout << "Parsing failed. Terrible job\n";
        return 1;
    }

    return 0;
}
