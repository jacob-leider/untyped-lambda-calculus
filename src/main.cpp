#include "helpers/Flags.h"
#include "lex/Lexer.h"
#include <cstddef>
#include <getopt.h>
#include <iostream>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "parse/LambdaAbstraction.h"
#include "parse/LambdaApplication.h"
#include "parse/LambdaTerm.h"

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

struct TraceFlags
{
    int parse;
    int lex; // TODO: At the moment there is no lex trace. Is this worth keeping
             // around just in case?
    int reduce;
};

struct CommandLineFlags
{
    int verbose;
    int strict;
    int performDeBruijnReduction;
    int port; // TODO: In addition to being an unused example option, this isn't
              // really a 'flag' at all
    TraceFlags traceFlags;
};

/// Output params: `tokens`
int doTokenization(CommandLineFlags commandLineFlags, const std::string &input,
                   std::vector<Token> &tokens)
{
    std::cout << "-- Lex --\n";

    Flags lexFlags;
    if (commandLineFlags.strict != 0)
    {
        lexFlags.Set(AppendEndToken);
    }

    Lexer lexer(untypedLambdaCalculusTokenSpec());

    auto tokensMaybe = lexer.Tokenize(input, lexFlags);

    if (!tokensMaybe.has_value())
    {
        std::cout << "* Lexer error. Fucking idiot.\n";
        return 1;
    }

    tokens = tokensMaybe.value();

    // TODO: Print some kind of notification or warning about there being no lex
    // trace and that --show-lex-trace just prints the lexer output.
    // Alternatively we could just rename the flag to --show-lex-output

    if (commandLineFlags.traceFlags.lex != 0)
    {
        int lineCount = 1;
        std::cout << "* Lexer output:\n";
        for (const auto &token : tokens)
        {
            std::cout << "* "
                      << std::format("{:<5}", std::to_string(lineCount) + ".")
                      << std::string(token) << '\n';

            lineCount++;
        }
    }

    return 0;
}

/// Output params: `termPtr`
int doParsing(CommandLineFlags commandLineFlags, std::vector<Token> tokens,
              std::unique_ptr<LambdaTerm> &termPtr)
{
    std::cout << "-- Parse --\n";

    Flags parseFlags;
    if (commandLineFlags.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger;

    termPtr = LambdaTerm::FromTokens(tokens, logger, parseFlags);

    int termIsSyntacticallyValid = 0;

    if (!termPtr)
    {
        termIsSyntacticallyValid = 0;
        std::cout << "* Awful news: Syntactically invalid term.\n";
    }
    else
    {
        termIsSyntacticallyValid = 1;
        std::cout << "* Excellent news: Syntactically valid term.\n";
        std::cout << "* Term as parsed: " << std::string(*termPtr) << "\n";
    }

    int lineCount = 1;
    if (commandLineFlags.traceFlags.parse != 0)
    {
        int relCallStackDepth = 0;

        std::cout << "* Trace:\n";
        for (const auto &logLine : logger.GetLogLines())
        {
            std::cout << "* "
                      << std::format("{:<5}", std::to_string(lineCount) + ".")
                      << std::string(static_cast<size_t>(2 * relCallStackDepth),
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

            lineCount++;
        }
    }

    if (termIsSyntacticallyValid == 0)
    {
        if (commandLineFlags.verbose)
        {
            std::cout << "* Term syntactically invalid. Exiting...\n";
        }

        return 1;
    }

    return 0;
}

/// Out params: `dbiTermPtr`
int doReduction(CommandLineFlags commandLineFlags,
                std::unique_ptr<LambdaTerm> termPtr,
                std::unique_ptr<LambdaTerm> &dbiTermPtr)
{
    std::cout << "-- Reduce --\n";
    Logger reductionLogger;

    dbiTermPtr = termPtr->ReduceToDeBruijnIndices(reductionLogger);

    int reductionSucceeded = 0;
    if (!dbiTermPtr)
    {
        reductionSucceeded = 0;
        std::cout << "* Awful news: Reduction failed.\n";
    }
    else
    {
        reductionSucceeded = 1;
        std::cout << "* Excellent news: Reduction succeeded.\n";
        std::cout << "* Reduced term as parsed: " << std::string(*termPtr)
                  << "\n";
    }

    if (commandLineFlags.traceFlags.reduce != 0)
    {
        std::cout << "* Trace:\n";
        for (auto line : reductionLogger.GetLogLines())
        {
            std::cout << "*   " << line.plainText << '\n';
        }
    }

    if (reductionSucceeded == 0)
    {
        if (commandLineFlags.verbose)
        {
            std::cout << "* Reduction failed. Exiting...\n";
        }

        return 1;
    }

    return 0;
}

int main(int argc, char **argv)
{

    if (argc < 2)
    {
        // Expects one input: a string
        std::cout << "Usage: ./main <expr>\n";
        return 1;
    }

    // +-----------------------------------------------------------------------+
    // |                            CLI FLAG CONFIG                            |
    // +-----------------------------------------------------------------------+

    // TODO: Just do this yourself at this point

    CommandLineFlags commandLineFlags = {};
    const std::array<option, 8> long_opts = {
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = &commandLineFlags.verbose,
            .val = 1,
        },
        option{
            .name = "show-lex-trace",
            .has_arg = no_argument,
            .flag = &commandLineFlags.traceFlags.lex,
            .val = 1,
        },
        option{
            .name = "show-reduce-trace",
            .has_arg = no_argument,
            .flag = &commandLineFlags.traceFlags.reduce,
            .val = 1,
        },
        option{
            .name = "show-parse-trace",
            .has_arg = no_argument,
            .flag = &commandLineFlags.traceFlags.parse,
            .val = 1,
        },
        option{
            .name = "reduce-to-dbin", // DBIN = De Bruijn Index Notation
            .has_arg = no_argument,
            .flag = &commandLineFlags.performDeBruijnReduction,
            .val = 1,
        },
        // TODO: Add a flag with a required argument so you don't need this as a
        // placeholder/example
        option{
            .name = "port",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = 'p',
        },
        option{
            .name = "strict",
            .has_arg = no_argument,
            .flag = &commandLineFlags.strict,
            .val = 1, // TODO: Don't use 's' for this
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    // +-----------------------------------------------------------------------+
    // |                              ARG PARSING                              |
    // +-----------------------------------------------------------------------+

    int opt;
    while ((opt = getopt_long(argc, argv, "p:s", long_opts.data(), nullptr)) !=
           -1)
    {
        switch (opt)
        {
        case 0:
            break;
        case 'p':
            commandLineFlags.port = std::stoi(optarg);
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

    if (positional_args.empty())
    {
        // Requires a positional arg unless we allow "--file/-f" in the future
        return 1;
    }

    std::string input(positional_args[0]);

    // +-----------------------------------------------------------------------+
    // |                           TOKENIZATION                                |
    // +-----------------------------------------------------------------------+

    std::vector<Token> tokens;
    if (doTokenization(commandLineFlags, input, tokens) != 0)
    {
        return 1;
    }

    // +-----------------------------------------------------------------------+
    // |                              PARSING                                  |
    // +-----------------------------------------------------------------------+

    std::unique_ptr<LambdaTerm> term;
    if (doParsing(commandLineFlags, tokens, term) != 0)
    {
        return 1;
    }

    // +-----------------------------------------------------------------------+
    // |                       ALPHA REDUCTION/CONVERSION                      |
    // +-----------------------------------------------------------------------+

    std::unique_ptr<LambdaTerm> dbiTerm;
    if (doReduction(commandLineFlags, std::move(term), dbiTerm) != 0)
    {
        return 1;
    }

    return 0;
}
