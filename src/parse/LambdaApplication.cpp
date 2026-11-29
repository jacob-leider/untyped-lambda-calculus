#include "LambdaApplication.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <optional>

std::optional<LambdaApplication>
LambdaApplication::FromTokens(const std::span<Token> &tokens, int depth,
                              int flags)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try application\n";

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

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

    auto firstTerm =
        LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1, flags = 0);
    if (!firstTerm.has_value())
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - first term parse failed\n";
        return {std::nullopt};
    }

    pos += firstTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Space)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - expected \" \"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                               applicand                               |
    // +-----------------------------------------------------------------------+

    auto secondTerm =
        LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1, flags = 0);
    if (!secondTerm.has_value())
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - second term parse failed\n";
        return {std::nullopt};
    }

    pos += secondTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::RParen)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "app - expected \")\"\n";
        return {std::nullopt};
    }

    pos++;

    if (pos < tokens.size() &&
        parserFlagIsSet(flags, ParserFlag::MustConsumeAllTokens))
    {
        // Did not consume all tokens.
        return {std::nullopt};
    }

    const auto term = LambdaApplication(firstTerm.value(), secondTerm.value(),
                                        tokens.subspan(0, pos), depth);

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed: " << std::string(term) << '\n';

    return {term};
}
