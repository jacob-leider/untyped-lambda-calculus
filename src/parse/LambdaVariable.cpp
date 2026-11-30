#include "LambdaVariable.h"
#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <cstddef>
#include <string>

std::optional<LambdaVariable>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth,
                           ParseLogger &logger, ParseFlags flags)
{
    logger.Log("try variable", {.depth = depth, .flags = flags});

    if (tokens.empty() || tokens[0].type() != Token::Name)
    {

        logger.Log("expected a name", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    auto term = LambdaVariable(tokens.subspan(0, 1), depth, logger);

    logger.Log("constructed" + std::string(term),
               {.depth = depth, .flags = flags});

    return {term};
}
