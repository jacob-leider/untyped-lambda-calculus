#include "LambdaAbstraction.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>
LambdaAbstraction::LambdaAbstraction(std::unique_ptr<LambdaVariable> parameter,
                                     std::unique_ptr<LambdaTerm> body,
                                     std::span<Token> tokens)
    : Term(tokens), _parameter(std::move(parameter)), _body(std::move(body))
{
}

std::optional<std::unique_ptr<LambdaAbstraction>>
LambdaAbstraction::FromTokens(const std::span<Token> &tokens, int depth,
                              Logger &logger, Flags flags)
{
    Flags sharedFlags;

    logger.Log("abs: enter");

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  'λ'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "lambda")
    {
        logger.Log(MakeFailureLog("lambda", tokens, pos));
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
        logger.Log(MakeFailureLog("variable", tokens, pos));
        return {std::nullopt};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "dot")
    {
        logger.Log(MakeFailureLog("dot", tokens, pos));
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
        logger.Log(MakeFailureLog("term", tokens, pos));
        return {std::nullopt};
    }

    pos += body.value()->size();

    // Note that we do NOT check for a "$" token here because the call to parse
    // the body should have consumed it already.

    // Good.
    auto term =
        LambdaAbstraction(std::move(arg.value()), std::move(body.value()),
                          tokens.subspan(0, pos));

    logger.Log("abs: constructed - " + std::string(term));

    return std::make_unique<LambdaAbstraction>(std::move(term));
}
