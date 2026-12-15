#include <cstddef>
#include <getopt.h>

#include "ProgramState.h"
#include "args.h"
#include "lex.h"
#include "parse.h"
#include "reduce.h"

/// Basic structure of the command line output during a phase is
/// 1. Header [always] ("Phase: *")
/// 2. Status [always] ("Status: success|failure - *")
/// 3. Output [always] ("Output: *")
/// 4. Trace [sometimes] ("Trace|Output: ...")

int main(int argc, char **argv)
{

    ProgramState programState{};

    if (parseCommandLine(programState, argc, argv) != 0)
    {
        return 1;
    }

    // Tokenization
    if (doTokenization(programState) != 0)
    {
        return 1;
    }

    // Parsing
    if (doParsing(programState) != 0)
    {
        return 1;
    }

    // Alpha conversion/reduction
    if (programState.commandLineArgs.performDeBruijnReduction !=
            0 /* Only reduce if requested */
        && doReduction(programState) != 0)
    {
        return 1;
    }

    return 0;
}
