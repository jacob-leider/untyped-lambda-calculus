#include "LambdaVariable.h"
#include "../lex/Token.h"
#include <cstddef>
#include <regex>
#include <string>

static const auto varPattern = "[a-z]+";

std::optional<LambdaVariable>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try variable\n";
    if (tokens.empty())
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "var - invalid: empty\n";
        return {std::nullopt};
    }

    const auto &token = tokens[0];

    if (token.type() != Token::Type::Name)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "var - not a name: " << std::string(tokens[0]) << '\n';
        return {std::nullopt};
    }

    auto term = LambdaVariable(tokens, depth);
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed: " << std::string(term) << '\n';
    return {term};
}
