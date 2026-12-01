#include "LambdaVariable.h"
#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <span>

LambdaVariable::LambdaVariable(std::span<Token> tokens) : LambdaTerm(tokens)
{
    if (tokens.size() != 1)
    {
        throw std::runtime_error("tried to construct a lambda variable "
                                 "with more than one token");
    }
}

std::optional<LambdaVariable>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth,
                           ParseLogger &logger, ParseFlags flags)
{
    logger.Log("try variable", {.depth = depth, .flags = flags});

    if (tokens.empty() || tokens[0].type() != Token::Name)
    {

        logger.Log("expected name", {.depth = depth, .flags = flags});
        return {std::nullopt};
    }

    auto term = LambdaVariable(tokens.subspan(0, 1));

    logger.Log("constructed" + std::string(term),
               {.depth = depth, .flags = flags});

    return {term};
}
