#include "LambdaVariable.h"
#include "../lex/Token.h"
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>

void LambdaVariable::Init()
{
    if (_tokensSpan.size() != 1)
    {
        throw std::runtime_error("Tried to construct a lambda variable "
                                 "with more than one token.");
    }

    const auto &token = _tokensSpan.front();

    if (token.type() != "var")
    {
        throw std::runtime_error(
            "Tried to construct a lambda variable with token of type `" +
            token.type() + "`. Expected a token of type `var`.");
    }

    _name = token.raw();
}

LambdaVariable::LambdaVariable(std::span<const Token> tokens) : Term(tokens)
{
    Init();
}

LambdaVariable::LambdaVariable(std::vector<Token> tokens)
    : Term(std::move(tokens))
{
    Init();
}

std::unique_ptr<LambdaVariable> LambdaVariable::FromName(std::string name)
{
    std::vector<Token> tokens{Token::MakeVariable(std::move(name))};
    auto term = LambdaVariable(tokens);
    return std::make_unique<LambdaVariable>(std::move(term));
}

std::string LambdaVariable::name() { return _name; }

LambdaVariable::operator std::string() { return name(); }

std::unique_ptr<LambdaVariable>
LambdaVariable::FromTokens(std::span<const Token> tokens, int depth,
                           Logger &logger, Flags flags)
{
    logger.LogEntry("var: entered");

    size_t pos = 0;

    if (tokens.empty() || tokens[pos].type() != "var")
    {
        logger.LogExit(MakeFailureLog("var", tokens, pos));
        return {};
    }

    auto term = LambdaVariable(tokens.subspan(pos, 1));

    logger.LogExit("var: constructed - " + std::string(term));

    return std::make_unique<LambdaVariable>(std::move(term));
}
