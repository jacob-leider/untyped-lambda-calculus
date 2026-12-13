#include "../parse/LambdaAbstraction.h"
#include "../parse/LambdaApplication.h"
#include "../parse/LambdaTerm.h"
#include "../parse/LambdaVariable.h"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

std::unique_ptr<LambdaTerm> LambdaTerm::ReduceToDeBruijnIndices(Logger &logger)
{
    std::unordered_map<std::string, int> freeVariables;
    std::unordered_map<std::string, int> boundVariables;

    DeBruijnIndexState state = {
        .freeVariables = freeVariables,
        .boundVariables = boundVariables,
    };

    return ReduceToDeBruijnIndices(state, logger);
}

std::unique_ptr<LambdaTerm>
LambdaTerm::ReduceToDeBruijnIndices(DeBruijnIndexState &state, Logger &logger)
{
    auto func = [this, &logger,
                 &state](const auto &ptr) -> std::unique_ptr<LambdaTerm>
    {
        if (!ptr)
        {
            logger.LogExit("ter: reduction failed");
            return {};
        }

        auto transformedTerm = ptr->ReduceToDeBruijnIndices(state, logger);

        if (!transformedTerm)
        {
            logger.LogExit("ter: reduction failed");
            return {};
        }

        return std::make_unique<LambdaTerm>(
            LambdaTerm(_tokensSpan, std::move(transformedTerm)));
    };

    auto overloadedFunc = overloaded{
        func,
    };

    return std::visit(overloadedFunc, _value);
}

std::unique_ptr<LambdaAbstraction>
LambdaAbstraction::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                           Logger &logger)
{
    logger.LogEntry("abs: enter");

    auto &boundVariables = state.boundVariables;

    auto transformedParameter =
        _parameter->ReduceToDeBruijnIndices(state, logger);

    if (!transformedParameter)
    {
        logger.LogExit("abs: reduction failed");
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
        logger.LogExit("abs: reduction failed");
        return {};
    }

    // FIXME: Does passing convertee's tokens in actually make sense? I do not
    // think so.
    auto term =
        LambdaAbstraction(std::move(transformedParameter),
                          std::move(transformedBody), _tokensSpan, true);

    logger.LogExit("abs: reduction succeeded");
    return std::make_unique<LambdaAbstraction>(std::move(term));
}

std::unique_ptr<LambdaApplication>
LambdaApplication::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                           Logger &logger)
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
        logger.LogExit("app: reduction failed");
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
        logger.LogExit("app: reduction failed");
        return {};
    }

    // FIXME: Does passing convertee's tokens in actually make sense? I do not
    // think so.
    auto term = LambdaApplication(std::move(transformedCaller),
                                  std::move(transformedCallee), _tokensSpan);

    return std::make_unique<LambdaApplication>(std::move(term));
}

std::unique_ptr<LambdaVariable>
LambdaVariable::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                        Logger &logger)
{
    auto &freeVariables = state.freeVariables;
    auto &boundVariables = state.freeVariables;

    if (boundVariables.contains(name()))
    {
        // Handle bound case.
        auto tramsformedVar =
            LambdaVariable::FromName(std::to_string(boundVariables[name()]));
        return tramsformedVar;
    }

    // Variable is free.

    if (!freeVariables.contains(name()))
    {
        // free and new.

        // TODO: Somehow demarcate the difference between free variables an
        // bound variables. Right now, a free variable and a bound variable can
        // be assigned the same index and collide.

        auto index = freeVariables.size();
        freeVariables[name()] = static_cast<int>(index);
    }

    auto tramsformedVar =
        LambdaVariable::FromName(std::to_string(freeVariables[name()]));
    return tramsformedVar;
}
