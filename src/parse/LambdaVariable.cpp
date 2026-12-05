#include "LambdaVariable.h"
#include "../lex/Token.h"
#include <memory>
#include <span>

LambdaVariable::LambdaVariable(std::span<Token> tokens) : Term(tokens)
{
    if (tokens.size() != 1)
    {
        throw std::runtime_error("tried to construct a lambda variable "
                                 "with more than one token");
    }
}

std::optional<std::unique_ptr<LambdaVariable>>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth,
                           Logger &logger, Flags flags)
{
    logger.Log("var: enter");

    if (tokens.empty() || tokens[0].type() != Token::Name)
    {

        logger.Log("var: failed - expected name");
        return {std::nullopt};
    }

    auto term = LambdaVariable(tokens.subspan(0, 1));

    logger.Log("var: constructed - " + std::string(term));

    return std::make_unique<LambdaVariable>(term);
}
