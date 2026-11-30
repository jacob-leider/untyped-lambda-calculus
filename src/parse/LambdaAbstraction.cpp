#include "LambdaAbstraction.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <optional>
#include <string>

std::optional<LambdaAbstraction>
LambdaAbstraction::FromTokens(const std::span<Token> &tokens, int depth,
                              ParseLogger &logger, ParseFlags flags)
{
    ParseFlags sharedFlags;

    logger.Log("Try abstraction", {.depth = depth, .flags = flags});

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  'λ'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Lambda)
    {
        logger.Log("expected \"λ\"", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                variable                               |
    // +-----------------------------------------------------------------------+

    auto arg = LambdaVariable::FromTokens(tokens.subspan(pos, 1), depth + 1,
                                          logger, flags = sharedFlags);
    if (!arg.has_value())
    {
        logger.Log("variable parse failed", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Dot)
    {
        logger.Log("expected \".\"", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  body                                 |
    // +-----------------------------------------------------------------------+

    ParseFlags bodyFlags = sharedFlags;
    if (flags.IsSet(MustConsumeAllTokens))
    {
        bodyFlags.Set(MustConsumeAllTokens);
    }

    auto body = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1, logger,
                                       flags = bodyFlags);
    if (!body.has_value())
    {
        logger.Log("body term parse failed", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos += body.value().size();

    if (pos < tokens.size() && flags.IsSet(MustConsumeAllTokens))
    {
        // Did not consume all tokens. Pretty sure parsing the body would catch
        // this anyway, but may as well be extra careful.
        return {std::nullopt};
    }

    // Good.
    auto term =
        LambdaAbstraction(arg.value(), body.value(), tokens.subspan(0, pos),
                          depth, logger, sharedFlags);

    logger.Log("constructed", {.depth = depth, .flags = flags});

    return {term};
}
