#include "reduce.h"
#include "ProgramState.h"

/// Out params: `dbiTermPtr`
int doReduction(ProgramState &programState)
{
    printLine(
        formatHeader1("Phase: Reduce (convert to De Bruijn index notation)"));

    auto &commandLineArgs = programState.commandLineArgs;

    if (!programState.parsedTerm)
    {
        // TODO: Handle
        // Internal error. There should be no way to call this when
        // `programState.tokens` is nullopt.
        return 1;
    }

    Logger logger(Logger::Loud);

    programState.dbiTerm =
        programState.parsedTerm->ReduceToDeBruijnIndices(logger);

    bool reduceSucceeded = !!programState.dbiTerm;

    printLine(formatHeader2(
        reduceSucceeded ? "Status: success - Alpha-conversion succeeded."
                        : "Status: failure - Alpha-conversion failed."));

    printLine(formatHeader2(
        "Output: " +
        (reduceSucceeded ? std::string(*programState.dbiTerm) : "<null>")));

    if (commandLineArgs.traceFlags.reduce != 0)
    {
        printLine(formatHeader2("Trace:"));
        printTrace(logger.PrettyPrintLogs());
    }

    if (reduceSucceeded)
    {
        return 0;
    }

    // Reduce failed

    if (commandLineArgs.verbose != 0)
    {
        printLine(formatLine("Exiting..."));
    }

    return 1;
}
