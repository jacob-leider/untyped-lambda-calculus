#include "LambdaAbstraction.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <optional>
#include <string>
LambdaAbstraction::LambdaAbstraction(LambdaVariable parameter, LambdaTerm body,
                                     std::span<Token> tokens)
    : LambdaTerm(tokens), _parameter(parameter), _body(body)
{
}

std::optional<LambdaAbstraction>
LambdaAbstraction::FromTokens(const std::span<Token> &tokens, int depth,
                              Logger &logger, Flags flags)
{
    Flags sharedFlags;

    logger.Log("abs: enter");

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  'λ'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Lam)
    {
        logger.Log("abs: failed - expected \"λ\"");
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
        logger.Log("abs: failed - expected variable");
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Dot)
    {
        logger.Log("abs: failed - expected \".\" (dot)");
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  body                                 |
    // +-----------------------------------------------------------------------+

    Flags bodyFlags = sharedFlags;
    if (flags.Test(MustConsumeAllTokens))
    {
        bodyFlags.Set(MustConsumeAllTokens);
    }

    auto body = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1, logger,
                                       flags = bodyFlags);
    if (!body.has_value())
    {
        logger.Log("abs: failed - expected term");
        return {std::nullopt};
    }

    pos += body.value().size();

    // Note that we do NOT check for a "$" token here because the call to parse
    // the body should have consumed it already.

    // Good.
    auto term =
        LambdaAbstraction(arg.value(), body.value(), tokens.subspan(0, pos));

    logger.Log("abs: constructed - " + std::string(term));

    return {term};
}
