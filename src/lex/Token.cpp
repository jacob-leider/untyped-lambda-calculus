#include "Token.h"
#include <format>
#include <iostream>
#include <optional>
#include <regex>

static const auto varPattern = "[a-z]+";
static const auto lambdaPattern = "λ";
static const auto dotPattern = "\\.";
static const auto lParenPattern = "\\(";
static const auto rParenPattern = "\\)";
static const auto spacePattern = " ";

static auto flags = std::regex_constants::match_continuous;
static const std::string patt =
    std::format("{}|{}|{}|{}|{}|{}", varPattern, lambdaPattern, dotPattern,
                lParenPattern, rParenPattern, spacePattern);

Token::Token(const std::string &raw) : _raw(raw)
{
    if (raw.starts_with("λ")) // 16 bits :/
    {
        _type = Lam;
        return;
    }

    if (raw.starts_with('.'))
    {
        _type = Dot;
        return;
    }

    if (raw.starts_with('('))
    {
        _type = LParen;
        return;
    }

    if (raw.starts_with(')'))
    {
        _type = RParen;
        return;
    }

    if (raw.starts_with(' '))
    {
        _type = Space;
        return;
    }

    // Must be a name.
    _type = Name;
}

Token::Token() : _raw("$")
{
    // Should ONLY be acessible by ::MakeEndToken
    _type = End;
}

std::optional<Token> Token::Consume(const std::string &str, size_t &pos)
{
    //
    std::regex pattern(patt);
    std::smatch match;

    if (!std::regex_search(str.cbegin() + static_cast<long>(pos), str.cend(),
                           match, pattern, flags))
    {
        // Failed
        // TODO: Point to the position in the error output
        return {std::nullopt};
    }

    auto token = match.str(0);

    pos += token.size();

    return {Token(token)};
}
