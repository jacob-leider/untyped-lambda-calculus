#include "lex/Lexer.h"
#include <cstddef>
#include <getopt.h>
#include <iostream>
#include <string>
#include <vector>

#include "parse/LambdaTerm.h"

int main(int argc, char **argv)
{
    // +-----------------------------------------------------------------------+
    // |                            Parse args                                 |
    // +-----------------------------------------------------------------------+

    // Defaults
    bool verbose = false;
    int port = 8080;

    if (argc < 2)
    {
        // Expects one input: a string
        std::cout << "Usage: ./main <expr>\n";
        return 1;
    }

    const std::array<option, 3> long_opts = {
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
        {
            .name = nullptr,
            .has_arg = 0,
            .flag = nullptr,
            .val = 0,
        },
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "vp:", long_opts.data(), nullptr)) !=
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

    std::string input(argv[1]);

    // +-----------------------------------------------------------------------+
    // |                          Tokenize input                               |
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

    size_t pos = 0;
    auto term = LambdaTerm::FromTokens(tokens, pos);

    if (term.has_value())
    {
        std::cout << "Parsed successfully!\n";
    }
    else
    {
        std::cout << "Parsing failed (oh brother...)\n";
    }

    return 0;
}
