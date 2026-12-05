#include "Term.h"
#include <span>

Term::Term(std::span<Token> tokens) : _tokens(tokens) {}

Term::operator std::string() const
{
    std::string out;
    for (const auto &tok : _tokens)
    {
        out += tok.raw();
    }
    return out;
}

size_t Term::size() { return _tokens.size(); }

std::string Term::MakeFailureLog(std::string expected,
                                 std::optional<Token> encountered)
{
    return "app: failed - expected " + expected + ", encountered " +
           (encountered.has_value() ? encountered.value().type() : "<EOF>");
}

std::string Term::MakeFailureLog(std::string expected, std::span<Token> tokens,
                                 size_t pos)
{
    if (pos >= tokens.size())
    {
        return MakeFailureLog(expected, {std::nullopt});
    }

    return MakeFailureLog(expected, tokens[pos]);
}
