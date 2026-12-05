#include "Term.h"
#include <span>

Term::Term(std::span<Token> tokens) : _tokens(tokens) {}

Term::operator std::string() const
{
    std::string out;
    for (const auto &tok : _tokens)
    {
        out += std::string(tok);
    }
    return out;
}

size_t Term::size() { return _tokens.size(); }
