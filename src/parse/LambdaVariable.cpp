#include "LambdaVariable.h"
#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

LambdaVariable::LambdaVariable(std::span<Token> tokens) : Term(tokens)
{
    if (tokens.size() != 1)
    {
        throw std::runtime_error("Tried to construct a lambda variable "
                                 "with more than one token.");
    }

    const auto &token = tokens.front();

    if (token.type() != "var")
    {
        throw std::runtime_error(
            "Tried to construct a lambda variable with token of type `" +
            token.type() + "`. Expected a token of type `var`.");
    }

    _name = token.raw();
}

std::string LambdaVariable::name() { return _name; }

LambdaVariable::operator std::string() { return _name; }

std::unique_ptr<LambdaVariable>
LambdaVariable::FromTokens(const std::span<Token> &tokens, int depth,
                           std::optional<Logger> &logger, Flags flags)
{
    Logger::MaybeLogLine(logger, "var: enter");

    size_t pos = 0;

    if (tokens.empty() || tokens[pos].type() != "var")
    {
        Logger::MaybeLogLine(logger, MakeFailureLog("var", tokens, pos));
        return {};
    }

    auto term = LambdaVariable(tokens.subspan(pos, 1));

    Logger::MaybeLogLine(logger, "var: constructed - " + std::string(term));

    return std::make_unique<LambdaVariable>(term);
}

auto makeVariableFromStr(std::string name)
{
    auto indexToken = Token::MakeVariable(std::move(name));
    std::vector<Token> indexTokenSingleton = {indexToken};
    auto term = LambdaVariable(std::span<Token>(indexTokenSingleton));
    return std::make_unique<LambdaVariable>(std::move(term));
}

std::unique_ptr<LambdaVariable>
LambdaVariable::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                        std::optional<Logger> &logger)
{
    auto &freeVariables = state.freeVariables;
    auto &boundVariables = state.freeVariables;

    if (boundVariables.contains(_name))
    {
        // Handle bound case.
        return makeVariableFromStr(std::to_string(boundVariables[_name]));
    }

    // Variable is free.

    if (!freeVariables.contains(_name))
    {
        // free and new.

        // TODO: Somehow demarcate the difference between free variables an
        // bound variables. Right now, a free variable and a bound variable can
        // be assigned the same index and collide.

        auto index = freeVariables.size();
        freeVariables[_name] = static_cast<int>(index);
    }

    return makeVariableFromStr(std::to_string(freeVariables[_name]));
}
