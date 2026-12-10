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
                              std::optional<Logger> &logger, Flags flags)
{
    Logger::MaybeLogLine(logger, "app: enter");

    Flags sharedFlags;

    size_t pos = 0;

    // +-----------------------------------------------------------------------+
    // |                                  '('                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "lparen")
    {
        Logger::MaybeLogLine(logger, MakeFailureLog("lparen", tokens, pos));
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
        Logger::MaybeLogLine(logger, MakeFailureLog("term", tokens, pos));
        return {};
    }

    pos += firstTerm->size();

    // +-----------------------------------------------------------------------+
    // |                                 space                                 |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "space")
    {
        Logger::MaybeLogLine(logger, MakeFailureLog("space", tokens, pos));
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
        Logger::MaybeLogLine(
            logger, "app: failed - expected term, encountered " +
                        (pos < tokens.size() ? tokens[pos].type() : "<EOF>"));
        return {};
    }

    pos += secondTerm->size();

    // +-----------------------------------------------------------------------+
    // |                                  ')'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "rparen")
    {
        Logger::MaybeLogLine(logger, MakeFailureLog("rparen", tokens, pos));
        return {};
    }

    pos++;

    auto term = LambdaApplication(std::move(firstTerm), std::move(secondTerm),
                                  tokens.subspan(0, pos));

    Logger::MaybeLogLine(logger, "app: constructed - " + std::string(term));

    return std::make_unique<LambdaApplication>(std::move(term));
}

std::unique_ptr<LambdaApplication>
LambdaApplication::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                           std::optional<Logger> &logger)
{
    auto &freeVariables = state.freeVariables;
    auto &boundVariables = state.boundVariables;

    // The "caller" and "callee" can both use anything not already in
    // `boundVariables` or `freeVariables` since bound variables in either
    // subterm are independent from bound variables in the other subterm. Of
    // course, this is **not** the case for free variables, and it does not
    // matter if one subterm mutates the free variables collection first.

    auto callerFreeVariables = freeVariables; // copy
    DeBruijnIndexState callerState = {
        .freeVariables = callerFreeVariables,
        .boundVariables = boundVariables,
    };
    auto transformedCaller =
        _function->ReduceToDeBruijnIndices(callerState, logger);

    if (!transformedCaller)
    {
        Logger::MaybeLogLine(logger, "app: reduction failed");
        return {};
    }

    auto calleeFreeVariables = freeVariables; // copy
    DeBruijnIndexState calleeState = {
        .freeVariables = calleeFreeVariables,
        .boundVariables = boundVariables,
    };
    auto transformedCallee =
        _applicand->ReduceToDeBruijnIndices(calleeState, logger);

    if (!transformedCallee)
    {
        Logger::MaybeLogLine(logger, "app: reduction failed");
        return {};
    }

    auto term = LambdaApplication(std::move(transformedCaller),
                                  std::move(transformedCallee), _tokens);

    return std::make_unique<LambdaApplication>(std::move(term));
}

LambdaApplication::operator std::string()
{
    return "(" + std::string(*_function) + " " + std::string(*_applicand) + ")";
}
