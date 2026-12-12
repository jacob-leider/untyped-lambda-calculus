#pragma once

#include <array>
#include <getopt.h>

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

std::array<option, 8> makeLongOpts(CommandLineFlags &clFlags);
