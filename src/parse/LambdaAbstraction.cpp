#include "LambdaAbstraction.h"

#include <cstddef>
#include <string>

std::optional<LambdaAbstraction>
LambdaAbstraction::FromTokens(const std::span<Token> &tokens, size_t &pos,
                              int depth)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try abstraction\n";

    const auto initialPos = pos;

    // +-----------------------------------------------------------------------+
    // |                                  'λ'                                  |
    // +-----------------------------------------------------------------------+

    /*
    if (tokens.size() < pos + 4)
    {
        std::cout << std::string((4 * depth) + 1, ' ') << "abs - Too small\n";
        pos = initialPos;
        return {std::nullopt};
    }
    */

    if (pos >= tokens.size() || tokens[pos].type() != Token::Lambda)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - expected \"λ\"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                variable                               |
    // +-----------------------------------------------------------------------+

    auto arg = LambdaVariable::FromTokens(tokens.subspan(pos, 1), depth + 1);
    if (!arg.has_value())
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - variable parse failed\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    /*
    if (tokens.size() < pos + 2)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - not enough remaining tokens after first arg\n";
        return {std::nullopt};
    }
    */

    if (pos >= tokens.size() || tokens[pos].type() != Token::Dot)
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << R"(abs - expected ".", received ")"
                  << std::string(tokens[pos]) << "\"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  body                                 |
    // +-----------------------------------------------------------------------+

    auto body = LambdaTerm::FromTokens(tokens, pos, depth + 1);
    if (!body.has_value())
    {
        pos = initialPos;
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - body term parse failed\n";
        return {std::nullopt};
    }

    // Good.
    auto term =
        LambdaAbstraction(arg.value(), body.value(),
                          tokens.subspan(initialPos, pos - initialPos), depth);

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed (abs): " << std::string(term) << '\n';

    return {term};
}
