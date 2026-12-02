#include "LambdaApplication.h"
#include "LambdaTerm.h"
#include <optional>
#include <span>

LambdaApplication::LambdaApplication(LambdaTerm function, LambdaTerm applicand,
                                     std::span<Token> tokens)
    : LambdaTerm(tokens), _function(function), _applicand(applicand)
{
}

std::optional<LambdaApplication>
LambdaApplication::FromTokens(const std::span<Token> &tokens, int depth,
                              Logger &logger, Flags flags)
{
    logger.Log("app: enter");

    Flags sharedFlags;

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::LParen)
    {
        logger.Log("app: failed - expected \"(\"\n");
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                function                               |
    // +-----------------------------------------------------------------------+

    auto firstTerm = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1,
                                            logger, flags = sharedFlags);
    if (!firstTerm.has_value())
    {
        logger.Log("app: failed - expected \"(\"\n");
        return {std::nullopt};
    }

    pos += firstTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Space)
    {
        logger.Log("app: failed - expected \" \" (space)\n");
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                               applicand                               |
    // +-----------------------------------------------------------------------+

    auto secondTerm = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1,
                                             logger, flags = sharedFlags);
    if (!secondTerm.has_value())
    {

        logger.Log("app: failed - expected term\n");
        return {std::nullopt};
    }

    pos += secondTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::RParen)
    {
        logger.Log("app: failed - expected \")\"\n");
        return {std::nullopt};
    }

    pos++;

    const auto term = LambdaApplication(firstTerm.value(), secondTerm.value(),
                                        tokens.subspan(0, pos));

    logger.Log("app: constructed - " + std::string(term));

    return {term};
}
