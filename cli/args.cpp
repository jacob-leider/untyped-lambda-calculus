#include "args.h"
#include "ProgramState.h"
#include "format.h"
#include "help.h"
#include <array>
#include <fstream>
#include <getopt.h>
#include <string>
#include <vector>

std::array<option, 8> makeLongOpts(CommandLineArgs &clFlags)
{
    // Weird syntax here. `clFlags` is a reference type parameter, so this
    // points the options' flags at the addresses of the members of the caller's
    // `CommandLineFlags` instance.
    return std::array<option, 8>({
        option{
            .name = "verbose",
            .has_arg = no_argument,
            .flag = &clFlags.verbose,
            .val = 1,
        },
        option{
            .name = "show-lex-trace",
            .has_arg = no_argument,
            .flag = &clFlags.traceFlags.lex,
            .val = 1,
        },
        option{
            .name = "show-reduce-trace",
            .has_arg = no_argument,
            .flag = &clFlags.traceFlags.reduce,
            .val = 1,
        },
        option{
            .name = "show-parse-trace",
            .has_arg = no_argument,
            .flag = &clFlags.traceFlags.parse,
            .val = 1,
        },
        option{
            .name = "reduce-to-dbin", // DBIN = De Bruijn Index Notation
            .has_arg = no_argument,
            .flag = &clFlags.performDeBruijnReduction,
            .val = 1,
        },
        option{
            .name = "file",
            .has_arg = required_argument,
            .flag = nullptr,
            .val = 'f',
        },
        option{
            .name = "strict",
            .has_arg = no_argument,
            .flag = &clFlags.strict,
            .val = 1, // TODO: Don't use 's' for this
        },
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    });
}

int populateInput(ProgramState &programState)
{
    if (programState.commandLineArgs.inputFilepath == nullptr)
    {
        // Most likely an actual bug in the code.
        return 1;
    }

    std::ifstream inputFile(programState.commandLineArgs.inputFilepath);

    if (!inputFile)
    {
        // Non-fatal logical error
        printLine("Unable to open input file. Exiting...");
        return 1;
    }

    std::string line;
    while (std::getline(inputFile, line))
    {
        programState.rawInput +=
            line + ' '; // Lexer parses newline as whitespace/delim
    }

    if (inputFile.bad())
    {
        // Catastrophe
        printLine("Encountered unrecoverable I/O error while reading input "
                  "file. Exiting...");
        return 1;
    }

    if (!inputFile.eof())
    {
        // Shouldn't we have read the whole thing?
        printLine("Encountered logical error while reading input "
                  "file. Exiting...");
        return 1;
    }

    return 0;
}

void printUsage()
{
    // Expects one input: a string
    for (const auto &line : usageText())
    {
        printLine(line);
    }
}

int getInput(ProgramState &programState,
             const std::vector<std::string> &positionalArgs)
{
    if (programState.commandLineArgs.getInputFromFile == 0)
    {
        if (positionalArgs.empty())
        {
            printUsage();
            return 1;
        }

        // Get first positional arg
        programState.rawInput = positionalArgs[0];
    }
    else
    {
        if (populateInput(programState) != 0)
        {
            return 1;
        }
    }

    return 0;
}

int parseCommandLine(ProgramState &programState, int argc, char **argv)
{
    auto &commandLineArgs = programState.commandLineArgs;

    int opt;
    while ((opt = getopt_long(argc, argv,
                              "f:", makeLongOpts(commandLineArgs).data(),
                              nullptr)) != -1)
    {
        switch (opt)
        {
        case 0:
            break;
        case 'f':
            commandLineArgs.getInputFromFile = 1;
            commandLineArgs.inputFilepath = optarg;
            break;
        default:
            return 1; // Prints automatic error message
        }
    }

    std::vector<std::string> positionalArgs;
    for (int i = optind; i < argc; ++i)
    {
        positionalArgs.emplace_back(argv[i]);
    }

    if (getInput(programState, positionalArgs) != 0)
    {
        return 1;
    }

    return 0;
}
