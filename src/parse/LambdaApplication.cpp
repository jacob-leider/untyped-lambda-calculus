#include "LambdaApplication.h"
#include "LambdaTerm.h"
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <utility>

LambdaApplication::LambdaApplication(std::unique_ptr<LambdaTerm> function,
                                     std::unique_ptr<LambdaTerm> applicand,
                                     std::span<Token> tokens)
    : Term(tokens), _function(std::move(function)),
      _applicand(std::move(applicand))
{
}

std::optional<std::unique_ptr<LambdaApplication>>
LambdaApplication::FromTokens(const std::span<Token> &tokens, int depth,
                              Logger &logger, Flags flags)
{
    logger.Log("app: enter");

    Flags sharedFlags;

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "lparen")
    {
        logger.Log(MakeFailureLog("lparen", tokens, pos));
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
        logger.Log(MakeFailureLog("term", tokens[pos]));
        return {std::nullopt};
    }

    pos += firstTerm.value()->size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "space")
    {
        logger.Log(MakeFailureLog("space", tokens, pos));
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

        logger.Log("app: failed - expected term, encountered " +
                   (pos < tokens.size() ? tokens[pos].type() : "<EOF>"));
        return {std::nullopt};
    }

    pos += secondTerm.value()->size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "rparen")
    {
        logger.Log(MakeFailureLog("rparen", tokens, pos));
        return {std::nullopt};
    }

    pos++;

    auto term = LambdaApplication(std::move(firstTerm.value()),
                                  std::move(secondTerm.value()),
                                  tokens.subspan(0, pos));

    logger.Log("app: constructed - " + std::string(term));

    return std::make_unique<LambdaApplication>(std::move(term));
}
