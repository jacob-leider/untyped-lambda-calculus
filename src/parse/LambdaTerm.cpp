#include "LambdaTerm.h"
#include <string>

LambdaTerm::LambdaTerm(std::span<Token> tokens, int depth)
    : _tokens(tokens), _depth(depth)
{
    //
}

LambdaTerm::operator std::string() const
{
    std::string out;
    for (const auto &tok : _tokens)
    {
        out += std::string(tok);
    }
    return out;
}
