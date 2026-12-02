#include "LambdaTerm.h"
#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaVariable.h"
#include <cstddef>
#include <optional>
#include <string>

std::optional<LambdaTerm> LambdaTerm::FromTokens(const std::span<Token> &tokens,
                                                 Logger &logger, Flags flags)
{
    return FromTokens(tokens, 0, logger, flags);
}

std::optional<LambdaTerm> LambdaTerm::FromTokens(const std::span<Token> &tokens,
                                                 int depth, Logger &logger,
                                                 Flags flags)
{
    size_t pos = 0;

    logger.Log("ter: enter");

    Flags sharedFlags;
    if (flags.Test(ParseFlag::MustConsumeAllTokens))
    {
        sharedFlags.Set(MustConsumeAllTokens);
    }

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens.subspan(0, 1), depth + 1,
                                          logger, flags = sharedFlags);
    if (var.has_value())
    {
        logger.Log("ter: constructed - " + std::string(var.value()));
        return var;
    }

    // Try as absraction
    // E -> λV.E
    auto abs = LambdaAbstraction::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (abs.has_value())
    {
        logger.Log("ter: constructed - " + std::string(abs.value()));
        return abs;
    }

    // Try as application
    // E -> (E E)
    auto app = LambdaApplication::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (app.has_value())
    {
        logger.Log("ter: constructed - " + std::string(app.value()));
        return app;
    }

    if (flags.Test(MustConsumeAllTokens) &&
        (pos >= tokens.size() || tokens[pos].type() != Token::End))
    {
        logger.Log("ter: failed - expected end");
        return {std::nullopt};
    }

    pos++;

    logger.Log("ter: failed - no match" + std::string(app.value()));
    return {std::nullopt};
}
