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

std::unique_ptr<LambdaApplication>
LambdaApplication::FromTokens(const std::span<Token> &tokens, int depth,
                              Logger &logger, Flags flags)
{
    logger.LogEntry("app: enter");

    Flags sharedFlags;

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "lparen")
    {
        logger.LogExit(MakeFailureLog("lparen", tokens, pos));
        return {};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                function                               |
    // +-----------------------------------------------------------------------+

    auto firstTerm = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1,
                                            logger, flags = sharedFlags);
    if (!firstTerm)
    {
        logger.LogExit(MakeFailureLog("term", tokens, pos));
        return {};
    }

    pos += firstTerm->size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "space")
    {
        logger.LogExit(MakeFailureLog("space", tokens, pos));
        return {};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                               applicand                               |
    // +-----------------------------------------------------------------------+

    auto secondTerm = LambdaTerm::FromTokens(tokens.subspan(pos), depth + 1,
                                             logger, flags = sharedFlags);
    if (!secondTerm)
    {
        logger.LogExit("app: failed - expected term, encountered " +
                       (pos < tokens.size() ? tokens[pos].type() : "<EOF>"));
        return {};
    }

    pos += secondTerm->size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "rparen")
    {
        logger.LogExit(MakeFailureLog("rparen", tokens, pos));
        return {};
    }

    pos++;

    auto term = LambdaApplication(std::move(firstTerm), std::move(secondTerm),
                                  tokens.subspan(0, pos));

    logger.LogExit("app: constructed - " + std::string(term));

    return std::make_unique<LambdaApplication>(std::move(term));
}

LambdaApplication::operator std::string()
{
    return "(" + std::string(*_function) + " " + std::string(*_applicand) + ")";
}
