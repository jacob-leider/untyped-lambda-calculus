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
                              ParseLogger &logger, ParseFlags flags)
{
    logger.Log("try application", {.depth = depth, .flags = flags});

    ParseFlags sharedFlags;

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::LParen)
    {
        logger.Log("expected \"(\"\n", {.depth = depth, .flags = flags});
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
        logger.Log("first term parse failed\"(\"\n",
                   {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos += firstTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::Space)
    {
        logger.Log("expected \" \"\n", {.depth = depth, .flags = flags});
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

        logger.Log("second term parse failed\n",
                   {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos += secondTerm.value().size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != Token::RParen)
    {
        logger.Log("expected \")\"\n", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    pos++;

    if (pos < tokens.size() && flags.Test(ParseFlag::MustConsumeAllTokens))
    {
        // Did not consume all tokens.
        return {std::nullopt};
    }

    const auto term = LambdaApplication(firstTerm.value(), secondTerm.value(),
                                        tokens.subspan(0, pos));

    logger.Log("constructed: " + std::string(term),
               {.depth = depth, .flags = flags});

    return {term};
}
