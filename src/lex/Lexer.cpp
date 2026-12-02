#include "Lexer.h"
static int MAX_ITERS = 1000;

// TODO: Take `verbose` and print the output if true
std::optional<std::vector<Token>> tokenize(const std::string &input,
                                           Flags flags)
{
    std::vector<Token> tokens;
    size_t pos = 0;
    int iters = 0;
    while (pos < input.size())
    {
        iters++;
        if (iters > MAX_ITERS)
        {
            std::cout << "Hit iteration limit\n";
            return {std::nullopt};
        }

        auto tok = Token::Consume(input, pos);
        if (!tok.has_value())
        {
            // TODO: Point to the position in the error output
            std::cout << "Unexpected character sequence '" << input[0]
                      << "...' at position " << pos << '\n';
            return {std::nullopt};
        }

        tokens.push_back(tok.value());
    }

    if (flags.Test(AppendEndToken))
    {
        tokens.push_back(Token::MakeEndToken());
    }

    return tokens;
}
