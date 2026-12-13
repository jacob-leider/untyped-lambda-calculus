#include "parse.h"
#include "ProgramState.h"
#include <span>

int doParsing(ProgramState &programState)
{
    printLine(formatHeader1("Phase: Parse"));

    auto &commandLineArgs = programState.commandLineArgs;
    if (!programState.tokens.has_value())
    {
        // TODO: Handle
        // Internal error. There should be no way to call this when
        // `programState.tokens` is nullopt.
        return 1;
    }

    auto &tokens = programState.tokens.value();

    Flags parseFlags;
    if (commandLineArgs.strict != 0)
    {
        parseFlags.Set(MustConsumeAllTokens);
    }

    Logger logger(Logger::Loud);

    programState.parsedTerm =
        LambdaTerm::FromTokens(tokens, logger, parseFlags);
    bool parserPassed = !!programState.parsedTerm;

    printLine(formatHeader2(
        parserPassed ? "Status: success - Term is syntactically valid."
                     : "Status: failure - "
                       "Term is "
                       "syntactically "
                       "invalid."));

    printLine(formatHeader2(
        "Output: " +
        (parserPassed ? std::string(*programState.parsedTerm) : "<null>")));

    if (commandLineArgs.traceFlags.parse != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (parserPassed)
    {
        return 0;
    }

    // Parsing failed

    // TODO: Should this depend on `verbose`? Consider what happens when
    // other flags are or aren't set.
    if (commandLineArgs.verbose != 0)
    {
        // TODO: This doesn't really fit with the current "header 1, header
        // 2, line" scheme.
        printLine(formatHeader2("Exiting..."));
    }

    return 1;
}
