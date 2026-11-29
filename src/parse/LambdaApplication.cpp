#include "LambdaApplication.h"
#include "LambdaTerm.h"

#include <cstddef>

std::optional<LambdaApplication>
LambdaApplication::FromTokens(const std::span<Token> &tokens, size_t &pos,
                              int depth)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try application\n";

    const auto initialPos = pos;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    /*
    if (tokens.size() < pos + 5)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - not enough tokens\n";
        return {std::nullopt};
    }
    */

    if (pos >= tokens.size() || tokens[pos].type() != Token::LParen)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - expected \"(\"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                function                               |
    // +-----------------------------------------------------------------------+

    auto firstTerm = LambdaTerm::FromTokens(tokens, pos, depth + 1);
    if (!firstTerm.has_value())
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - first term parse failed\n";
        return {std::nullopt};
    }

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    /*
    if (tokens.size() < pos + 3)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - not enough tokens left after first term\n";
        return {std::nullopt};
    }
    */

    // Need this token to be a space
    if (pos >= tokens.size() || tokens[pos].type() != Token::Space)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - expected \" \"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                               applicand                               |
    // +-----------------------------------------------------------------------+

    auto secondTerm = LambdaTerm::FromTokens(tokens, pos, depth + 1);
    if (!secondTerm.has_value())
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - second term parse failed\n";
        return {std::nullopt};
    }

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    // Need (exactly) one more token: a closing parenthesis.
    /*
    if (tokens.size() < pos + 1)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - missing closing parenthesis\n";
        pos = initialPos;
        return {std::nullopt};
    }
    */

    if (pos >= tokens.size() || tokens[pos].type() != Token::RParen)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - expected \")\"\n";
        return {std::nullopt};
    }

    pos++;

    const auto term =
        LambdaApplication(firstTerm.value(), secondTerm.value(),
                          tokens.subspan(initialPos, pos - initialPos), depth);

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed: " << std::string(term) << '\n';

    return {term};
}
