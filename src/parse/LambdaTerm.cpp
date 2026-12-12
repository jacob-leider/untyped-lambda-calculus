#include "LambdaTerm.h"
#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaVariable.h"

#include <cstddef>
#include <getopt.h>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>

LambdaTerm::LambdaTerm(std::span<Token> tokens) : Term(tokens) {}

std::unique_ptr<LambdaTerm>
LambdaTerm::FromTokens(const std::span<Token> &tokens, Logger &logger,
                       Flags flags)
{
    return FromTokens(tokens, 0, logger, flags);
}

static std::unique_ptr<LambdaTerm>
checkForEndAndReturn(LambdaTerm term, const std::span<Token> &tokens,
                     Logger &logger, Flags flags)
{
    if (flags.Test(MustConsumeAllTokens) &&
        (!tokens.empty() && !tokens[0].IsEnd()))
    {
        logger.LogExit("ter: failed - expected end, encountered " +
                       (!tokens.empty() ? tokens[0].type() : "<EOF>"));
        return {};
    }

    return std::make_unique<LambdaTerm>(std::move(term));
}

// TODO: Abstract away a single parse step
//
// A parse step consists of:
//
// 1. checking whether there are enough tokens to parse the next subterm
// 2. attempting to parse the subterm
// 3. advancing `pos` if the parse succeeded
// 4. returning failure if the parse failed
//
// We may or may not want to keep the subterm, and a subterm may or may not
// have a MakeTokens implementation (and class representation). If no MakeTokens
// implementation exists, it is assumed that we don't want to keep the
// subterm.
//
// Subterms are collected in the last phase of parsing for a given term.

std::unique_ptr<LambdaTerm>
LambdaTerm::FromTokens(const std::span<Token> &tokens, int depth,
                       Logger &logger, Flags flags)
{
    size_t pos = 0;

    logger.LogEntry("ter: enter");

    Flags sharedFlags;
    if (flags.Test(ParseFlag::MustConsumeAllTokens))
    {
        sharedFlags.Set(MustConsumeAllTokens);
    }

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens, depth + 1, logger,
                                          flags = sharedFlags);
    if (var)
    {
        logger.LogExit("ter: constructed - " + std::string(*var));

        pos += var->size();
        auto usedTokens = tokens.subspan(0, pos);
        auto remainingTokens = tokens.subspan(pos);

        return checkForEndAndReturn(LambdaTerm(usedTokens, std::move(var)),
                                    remainingTokens, logger, flags);
    }

    // Try as absraction
    // E -> λV.E
    auto abs = LambdaAbstraction::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (abs)
    {
        logger.LogExit("ter: constructed - " + std::string(*abs));

        pos += abs->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(LambdaTerm(usedToks, std::move(abs)),
                                    remainingToks, logger, flags);
    }

    // Try as application
    // E -> (E E)
    auto app = LambdaApplication::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (app)
    {
        logger.LogExit("ter: constructed - " + std::string(*app));

        pos += app->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(LambdaTerm(usedToks, std::move(app)),
                                    remainingToks, logger, flags);
    }

    logger.LogExit("ter: failed - no match");

    return {};
}

LambdaTerm::operator std::string()
{
    auto func = [](const auto &ptr) // Reference to a unique_ptr
    { return !ptr ? "<uninitialized>" : std::string(*ptr); };

    auto overloadedFunc = overloaded{
        func,
    };

    return std::visit(overloadedFunc, _value);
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

        auto transformedVar = ptr->ReduceToDeBruijnIndices(state, logger);

        if (!transformedVar)
        {
            logger.LogExit("ter: reduction failed");
            return {};
        }

        return std::make_unique<LambdaTerm>(
            LambdaTerm(_tokens, std::move(transformedVar)));
    };

    auto overloadedFunc = overloaded{
        func,
    };

    return std::visit(overloadedFunc, _value);
}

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
