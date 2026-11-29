#include "LambdaVariable.h"
#include "../lex/Token.h"
#include <cstddef>
#include <string>

std::optional<LambdaVariable>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth, int flags)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try variable\n";

    if (tokens.empty() || tokens[0].type() != Token::Name)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "var - expected a name: " << std::string(tokens[0])
                  << '\n';
        return {std::nullopt};
    }

    auto term = LambdaVariable(tokens.subspan(0, 1), depth);

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed: " << std::string(term) << '\n';

    return {term};
}
