#include "helpers/Flags.h"
#include "lex/Lexer.h"
#include <cstddef>
#include <getopt.h>
#include <iostream>
#include <optional>
#include <ostream>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

#include "parse/LambdaAbstraction.h"
#include "parse/LambdaApplication.h"
#include "parse/LambdaTerm.h"
#include "parse/LambdaVariable.h"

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

    Flags lexFlags;
    if (mustConsumeEntireString)
    {
        lexFlags.Set(AppendEndToken);
    }

    Lexer lexer(untypedLambdaCalculusTokenSpec());

    auto tokensMaybe = lexer.Tokenize(input, lexFlags);

    if (!tokensMaybe.has_value())
    {
        std::cout << "Lexer error. Fucking idiot.\n";
        return 1;
    }

    const auto &tokens = std::span<Token>(tokensMaybe.value());

    if (verbose)
    {
        std::cout << "Lexer output:\n";
        for (const auto &token : tokens)
        {
            std::cout << std::string(token) << '\n';
        }
        std::cout << '\n';
    }

    // +-----------------------------------------------------------------------+
    // |                              PARSING                                  |
    // +-----------------------------------------------------------------------+

    Flags parseFlags;
    if (mustConsumeEntireString)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger;

    auto term = LambdaTerm::FromTokens(tokens, logger, parseFlags);

    // +-----------------------------------------------------------------------+
    // |                              RESULTS                                  |
    // +-----------------------------------------------------------------------+
    int rc = 0;

    if (!term)
    {
        rc = 1;
        std::cout << "Awful news: Syntactically invalid term.\n";
    }
    else
    {
        rc = 0;
        std::cout << "Excellent news: Syntactically valid term.\n";
    }

    if (verbose)
    {
        int relCallStackDepth = 0;

        std::cout << "Trace:\n";
        for (const auto &logLine : logger.GetLogLines())
        {
            std::cout << std::string(static_cast<size_t>(2 * relCallStackDepth),
                                     ' ')
                      << logLine.plainText << '\n';

            // As of now, we follow an unenforced rule where we only log twice
            // per function: Once upon entry and once before exit. Thus, we
            // may determine from the log whether we are stepping into, or
            // stepping out of a function, and thereby keep track of the
            // relative call stack depth.
            //
            //     TODO: Cast off this terrible convention and log the damned
            //     depth as god intended. Better yet, have the logger increment
            //     on entry and decrement on exit automatically. Not sure how to
            //     do that. Get on it, future self.
            //
            //     TODO: In the mean time, at least stop matching "enter" to
            //     determine entry. That is jank as hell.
            //
            if (logLine.plainText.find("enter") != std::string::npos)
            {
                relCallStackDepth++;
            }
            else
            {
                relCallStackDepth--;
            }
        }
    }

    Logger reductionLogger;

    auto dbiTerm = term->ReduceToDeBruijnIndices(reductionLogger);

    auto dbiTermStr = std::string(*dbiTerm);
    std::cout << dbiTermStr << '\n';

    return rc;
}
