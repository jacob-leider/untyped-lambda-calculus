#include "helpers/Flags.h"
#include "helpers/Logger.h"
#include "lex/Lexer.h"
#include <cstddef>
#include <format>
#include <getopt.h>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "../cli/args.h"
#include "../cli/format.h"
#include "lex/untypedlambdacalculus.h"
#include "parse/LambdaAbstraction.h"
#include "parse/LambdaApplication.h"
#include "parse/LambdaTerm.h"

/// Basic structure of the command line output during a phase is
/// 1. Header [always] ("Phase: *")
/// 2. Status [always] ("Status: success|failure - *")
/// 3. Output [always] ("Output: *")
/// 4. Trace [sometimes] ("Trace|Output: ...")

// TODO: Move the do* functions and arg parsing logic to ~/cli/

static void printLexerOutput(std::vector<Token> tokens)
{
    int lineCount = 1;
    for (const auto &token : tokens)
    {
        printLine(formatLine(std::format(
            "{:<5}{}", std::to_string(lineCount) + ".", std::string(token))));
        lineCount++;
    }
}

/// Output params: `tokens`
int doTokenization(CommandLineArgs commandLineFlags, const std::string &input,
                   std::vector<Token> &tokens)
{
    printLine(formatHeader1("Phase: Lex"));

    Flags lexFlags;
    if (commandLineFlags.strict != 0)
    {
        lexFlags.Set(AppendEndToken);
    }

    Lexer lexer(UntypedLambdaCalculusTokens());
    auto tokensMaybe = lexer.Tokenize(input, lexFlags);

    bool lexerPassed = tokensMaybe.has_value();
    printLine(formatHeader2(lexerPassed
                                ? "Status: success - Tokenization succeeded"
                                : "Status: failure - Tokenization failed"));

    printLine(formatHeader2(
        "(!) Note: Lexer currently does not record a trace. --show-lex-trace "
        "determines whether the output token sequence is shown. Nothing is "
        "printed on failure."));

    // If lexer failed, `tokens.value()` is nullopt, so don't try to iterate
    // over it.
    if (lexerPassed && commandLineFlags.traceFlags.lex != 0)
    {
        printLine(formatHeader2("Output:")); // TODO: Re-title
        printLexerOutput(tokensMaybe.value());
    }

    if (lexerPassed)
    {
        tokens = tokensMaybe.value();
        return 0;
    }

    // Lexer failed

    printLine(formatHeader2("Exiting..."));
    return 1;
}

/// Output params: `termPtr`
int doParsing(CommandLineArgs commandLineFlags, std::vector<Token> tokens,
              std::unique_ptr<LambdaTerm> &termPtr)
{
    printLine(formatHeader1("Phase: Parse"));

    Flags parseFlags;
    if (commandLineFlags.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger(Logger::Loud);
    termPtr = LambdaTerm::FromTokens(tokens, logger, parseFlags);
    bool parserPassed = !!termPtr;

    printLine(formatHeader2(
        parserPassed ? "Status: success - Term is syntactically valid."
                     : "Status: failure - "
                       "Term is "
                       "syntactically "
                       "invalid."));

    printLine(formatHeader2("Output: " +
                            (parserPassed ? std::string(*termPtr) : "<null>")));

    if (commandLineFlags.traceFlags.parse != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (parserPassed)
    {
        return 0;
    }

    // Parser failed

    // TODO: Should this depend on `verbose`? Consider what happens when
    // other flags are or aren't set.
    if (commandLineFlags.verbose != 0)
    {
        // TODO: This doesn't really fit with the current "header 1, header
        // 2, line" scheme.
        printLine(formatHeader2("Exiting..."));
    }

    return 1;
}

/// Out params: `dbiTermPtr`
int doReduction(CommandLineArgs commandLineFlags,
                std::unique_ptr<LambdaTerm> termPtr,
                std::unique_ptr<LambdaTerm> &dbiTermPtr)
{
    printLine(
        formatHeader1("Phase: Reduce (convert to De Bruijn index notation)"));

    Logger logger(Logger::Loud);

    dbiTermPtr = termPtr->ReduceToDeBruijnIndices(logger);

    bool reduceSucceeded = !!dbiTermPtr;

    printLine(formatHeader2(
        reduceSucceeded ? "Status: success - Alpha-conversion succeeded."
                        : "Status: failure - Alpha-conversion failed."));

    printLine(formatHeader2(
        "Output: " + (reduceSucceeded ? std::string(*termPtr) : "<null>")));

    if (commandLineFlags.traceFlags.reduce != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (reduceSucceeded)
    {
        return 0;
    }

    // Reduce failed

    if (commandLineFlags.verbose != 0)
    {
        printLine(formatLine("Exiting..."));
    }

    return 1;
}

auto parseCommandLine(CommandLineArgs &commandLineFlags,
                      std::vector<std::string> &positionalArgs, int argc,
                      char **argv)
{
    auto long_opts = makeLongOpts(commandLineFlags);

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

    for (int i = optind; i < argc; ++i)
    {
        positionalArgs.emplace_back(argv[i]);
    }

    if (positionalArgs.empty())
    {
        // Requires a positional arg unless we allow "--file/-f" in the future
        return 1;
    }

    return 0;
}
int doReduction(CommandLineArgs commandLineFlags,
                std::unique_ptr<LambdaTerm> termPtr,
                std::unique_ptr<LambdaTerm> &dbiTermPtr)
{
    printLine(
        formatHeader1("Phase: Reduce (convert to De Bruijn index notation)"));

    Logger logger(Logger::Loud);

    dbiTermPtr = termPtr->ReduceToDeBruijnIndices(logger);

    bool reduceSucceeded = !!dbiTermPtr;

    printLine(formatHeader2(
        reduceSucceeded ? "Status: success - Alpha-conversion succeeded."
                        : "Status: failure - Alpha-conversion failed."));

    printLine(formatHeader2(
        "Output: " + (reduceSucceeded ? std::string(*termPtr) : "<null>")));

    if (commandLineFlags.traceFlags.reduce != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (reduceSucceeded)
    {
        return 0;
    }

    // Reduce failed

    if (commandLineFlags.verbose != 0)
    {
        printLine(formatLine("Exiting..."));
    }

    return 1;
}

int doParsing(CommandLineArgs commandLineFlags, std::vector<Token> tokens,
              std::unique_ptr<LambdaTerm> &termPtr)
{
    printLine(formatHeader1("Phase: Parse"));

    Flags parseFlags;
    if (commandLineFlags.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger(Logger::Loud);
    termPtr = LambdaTerm::FromTokens(tokens, logger, parseFlags);
    bool parserPassed = !!termPtr;

    printLine(formatHeader2(
        parserPassed ? "Status: success - Term is syntactically valid."
                     : "Status: failure - "
                       "Term is "
                       "syntactically "
                       "invalid."));

    printLine(formatHeader2("Output: " +
                            (parserPassed ? std::string(*termPtr) : "<null>")));

    if (commandLineFlags.traceFlags.parse != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (parserPassed)
    {
        return 0;
    }

    // Parser failed

    // TODO: Should this depend on `verbose`? Consider what happens when
    // other flags are or aren't set.
    if (commandLineFlags.verbose != 0)
    {
        // TODO: This doesn't really fit with the current "header 1, header
        // 2, line" scheme.
        printLine(formatHeader2("Exiting..."));
    }

    return 1;
}

int doParsing(CommandLineArgs commandLineFlags, std::vector<Token> tokens,
              std::unique_ptr<LambdaTerm> &termPtr)
{
    printLine(formatHeader1("Phase: Parse"));

    Flags parseFlags;
    if (commandLineFlags.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger(Logger::Loud);
    termPtr = LambdaTerm::FromTokens(tokens, logger, parseFlags);
    bool parserPassed = !!termPtr;

    printLine(formatHeader2(
        parserPassed ? "Status: success - Term is syntactically valid."
                     : "Status: failure - "
                       "Term is "
                       "syntactically "
                       "invalid."));

    printLine(formatHeader2("Output: " +
                            (parserPassed ? std::string(*termPtr) : "<null>")));

    if (commandLineFlags.traceFlags.parse != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (parserPassed)
    {
        return 0;
    }

    // Parser failed

    // TODO: Should this depend on `verbose`? Consider what happens when
    // other flags are or aren't set.
    if (commandLineFlags.verbose != 0)
    {
        // TODO: This doesn't really fit with the current "header 1, header
        // 2, line" scheme.
        printLine(formatHeader2("Exiting..."));
    }

    return 1;
}

int main(int argc, char **argv)
{
    // +-----------------------------------------------------------------------+
    // |                         COMMAND LINE PARSING                          |
    // +-----------------------------------------------------------------------+

    if (argc < 2)
    {
        // Expects one input: a string
        std::cout << "Usage: ./main <expr>\n";
        return 1;
    }

    std::vector<std::string> positionalArgs;
    CommandLineArgs commandLineFlags;
    if (parseCommandLine(commandLineFlags, positionalArgs, argc, argv) != 0)
    {
        return 1;
    }

    std::string input(positionalArgs[0]);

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
