#include "LambdaAbstraction.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <optional>
#include <string>

std::optional<LambdaAbstraction>
LambdaAbstraction::FromTokens(const std::span<Token> &tokens, int depth,
                              int flags)
{
    int sharedFlags = 0;

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try abstraction\n";

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  'λ'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Lambda)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - expected \"λ\"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                variable                               |
    // +-----------------------------------------------------------------------+

    auto arg = LambdaVariable::FromTokens(tokens.subspan(pos, 1), depth + 1,
                                          flags = sharedFlags);
    if (!arg.has_value())
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - variable parse failed\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Dot)
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << R"(abs - expected ".", received ")"
                  << std::string(tokens[pos]) << "\"\n";
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  body                                 |
    // +-----------------------------------------------------------------------+

    int bodyFlags = sharedFlags;
    if (parserFlagIsSet(flags, ParserFlag::MustConsumeAllTokens))
    {
        bodyFlags = setParserFlag(bodyFlags, ParserFlag::MustConsumeAllTokens);
    }

    auto body = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1,
                                       flags = bodyFlags);
    if (!body.has_value())
    {
        std::cout << std::string((4 * depth) + 1, ' ')
                  << "abs - body term parse failed\n";
        return {std::nullopt};
    }

    pos += body.value().size();

    if (pos < tokens.size() &&
        parserFlagIsSet(flags, ParserFlag::MustConsumeAllTokens))
    {
        // Did not consume all tokens. Pretty sure parsing the body would catch
        // this anyway, but may as well be extra careful.
        return {std::nullopt};
    }

    // Good.
    auto term = LambdaAbstraction(arg.value(), body.value(),
                                  tokens.subspan(0, pos), depth);

    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "ter - constructed (abs): " << std::string(term) << '\n';

    return {term};
}
