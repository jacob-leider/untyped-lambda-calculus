#include "Term.h"
#include <span>

Term::Term(std::span<const Token> tokensSpan) : _tokensSpan(tokensSpan) {}

Term::Term(std::vector<Token> tokens)
    : _tokens(tokens), _tokensSpan(_tokens.value())
{
}

Term::operator std::string() const
{
    std::string out;
    for (const auto &tok : _tokensSpan)
    {
        out += tok.raw();
    }
    return out;
}

size_t Term::size() { return _tokensSpan.size(); }

std::string Term::MakeFailureLog(const std::string &expected,
                                 std::optional<const Token> encountered)
{
    return "app: failed - expected " + expected + ", encountered " +
           (encountered.has_value() ? encountered.value().type() : "<EOF>");
}

std::string Term::MakeFailureLog(const std::string &expected,
                                 std::span<const Token> tokens, size_t pos)
{
    if (pos >= tokens.size())
    {
        return MakeFailureLog(expected, {std::nullopt});
    }

    return MakeFailureLog(expected, tokens[pos]);
}
