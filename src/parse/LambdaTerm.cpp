#include "LambdaTerm.h"
#include <string>
#include <sys/_pthread/_pthread_types.h>

LambdaTerm::LambdaTerm(std::span<Token> tokens) : _tokens(tokens)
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
