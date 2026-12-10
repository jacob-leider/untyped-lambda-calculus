#include "LambdaAbstraction.h"
#include "LambdaTerm.h"

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <string>
#include <utility>

LambdaAbstraction::LambdaAbstraction(std::unique_ptr<LambdaVariable> parameter,
                                     std::unique_ptr<LambdaTerm> body,
                                     std::span<Token> tokens,
                                     bool debruijnIndexNotation)
    : Term(tokens), _parameter(std::move(parameter)), _body(std::move(body)),
      _debruijnIndexNotation(debruijnIndexNotation)
{
}

std::unique_ptr<LambdaAbstraction>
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
        return {};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                variable                               |
    // +-----------------------------------------------------------------------+

    auto arg = LambdaVariable::FromTokens(tokens.subspan(pos, 1), depth + 1,
                                          logger, flags = sharedFlags);
    if (!arg)
    {
        logger.Log(MakeFailureLog("variable", tokens, pos));
        return {};
    }

    pos++;

    // +-----------------------------------------------------------------------+
    // |                                  '.'                                  |
    // +-----------------------------------------------------------------------+

    if (pos >= tokens.size() || tokens[pos].type() != "dot")
    {
        logger.Log(MakeFailureLog("dot", tokens, pos));
        return {};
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
    if (!body)
    {
        logger.Log(MakeFailureLog("term", tokens, pos));
        return {};
    }

    pos += body->size();

    // Note that we do NOT check for a "$" token here because the call to parse
    // the body should have consumed it already.

    // Good.
    auto term = LambdaAbstraction(std::move(arg), std::move(body),
                                  tokens.subspan(0, pos));

    logger.Log("abs: constructed - " + std::string(term));

    return std::make_unique<LambdaAbstraction>(std::move(term));
}

std::unique_ptr<LambdaAbstraction>
LambdaAbstraction::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                           Logger &logger)
{
    auto &boundVariables = state.boundVariables;

    auto transformedParameter =
        _parameter->ReduceToDeBruijnIndices(state, logger);

    if (!transformedParameter)
    {
        logger.Log("abs: reduction failed");
        return {};
    }

    // parameter binds all instances in `body`.
    // TODO: Reserve an index, map the variable (of `_parameter`) name to it.

    const auto var = transformedParameter->name();
    int varIndex = static_cast<int>(boundVariables.size());
    boundVariables[var] = varIndex;

    auto transformedBody = _body->ReduceToDeBruijnIndices(state, logger);

    // Above us, λx no longer binds x. So we remove it from `boundVariables`.

    boundVariables.erase(var);

    if (!transformedBody)
    {
        logger.Log("abs: reduction failed");
        return {};
    }

    auto term = LambdaAbstraction(std::move(transformedParameter),
                                  std::move(transformedBody), _tokens, true);

    return std::make_unique<LambdaAbstraction>(std::move(term));
}

LambdaAbstraction::operator std::string()
{
    return "λ" + (_debruijnIndexNotation ? "" : std::string(*_parameter)) +
           "." + std::string(*_body);
}
