#include <cstddef>

#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaTerm.h"
#include "LambdaVariable.h"

std::optional<LambdaTerm> LambdaTerm::FromTokens(const std::span<Token> &tokens,
                                                 int depth, ParseLogger &logger,
                                                 ParseFlags flags)
{
    logger.Log("try term", {.depth = depth, .flags = flags});

    ParseFlags sharedFlags;
    if (flags.IsSet(ParseFlag::MustConsumeAllTokens))
    {
        sharedFlags.Set(MustConsumeAllTokens);
    }

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens.subspan(0, 1), depth + 1,
                                          logger, flags = sharedFlags);
    if (var.has_value())
    {
        logger.Log("constructed" + std::string(var.value()),
                   {.depth = depth, .flags = flags});
        return var;
    }

    // Try as absraction
    // E -> λV.E
    auto abs = LambdaAbstraction::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (abs.has_value())
    {
        logger.Log("constructed" + std::string(abs.value()),
                   {.depth = depth, .flags = flags});
        return abs;
    }

    // Try as application
    // E -> (E E)
    auto app = LambdaApplication::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (app.has_value())
    {
        logger.Log("constructed" + std::string(app.value()),
                   {.depth = depth, .flags = flags});
        return app;
    }

    logger.Log("failed" + std::string(app.value()),
               {.depth = depth, .flags = flags});
    return {std::nullopt};
}
