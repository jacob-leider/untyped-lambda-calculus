#include "args.h"
#include <array>

std::array<option, 8> makeLongOpts(CommandLineFlags &clFlags)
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
