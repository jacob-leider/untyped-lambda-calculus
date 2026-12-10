#include "LambdaTerm.h"
#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaVariable.h"

#include <cstddef>
#include <getopt.h>
#include <memory>
#include <optional>
#include <utility>
#include <variant>

LambdaTerm::LambdaTerm(std::span<Token> tokens) : Term(tokens) {}

std::unique_ptr<LambdaTerm>
LambdaTerm::FromTokens(const std::span<Token> &tokens, Logger &logger,
                       Flags flags)
{
    std::optional<Logger> maybeLogger(logger);
    auto term = FromTokens(tokens, 0, maybeLogger, flags);
    logger = maybeLogger.value();
    return term;
}

static std::unique_ptr<LambdaTerm>
checkForEndAndReturn(LambdaTerm term, const std::span<Token> &tokens,
                     std::optional<Logger> &logger, Flags flags)
{
    if (flags.Test(MustConsumeAllTokens) &&
        (!tokens.empty() && !tokens[0].IsEnd()))
    {
        Logger::MaybeLogLine(
            logger, "ter: failed - expected end, encountered " +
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
                       std::optional<Logger> &logger, Flags flags)
{
    size_t pos = 0;

    Logger::MaybeLogLine(logger, "ter: enter");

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
        Logger::MaybeLogLine(logger, "ter: constructed - " + std::string(*var));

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
        Logger::MaybeLogLine(logger, "ter: constructed - " + std::string(*abs));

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
        Logger::MaybeLogLine(logger, "ter: constructed - " + std::string(*app));

        pos += app->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(LambdaTerm(usedToks, std::move(app)),
                                    remainingToks, logger, flags);
    }

    Logger::MaybeLogLine(logger, "ter: failed - no match");

    return {};
}

LambdaTerm::operator std::string()
{
    std::string subTermString = std::visit(
        overloaded{
            [](const auto &ptr)
            {
                if (!ptr)
                {
                    return std::string("<uninitialized>");
                }

                auto subTermString = std::string(*ptr);

                return subTermString;
            },
        },
        _value);

    return subTermString;
}

std::unique_ptr<LambdaTerm>
LambdaTerm::ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                                    std::optional<Logger> &logger)
{
    if (auto *pval = std::get_if<std::unique_ptr<LambdaVariable>>(&_value))
    {
        // Variable
        auto transformedVar = (*pval)->ReduceToDeBruijnIndices(state, logger);

        if (!transformedVar)
        {
            Logger::MaybeLogLine(logger, "ter: reduction failed");
            return {};
        }

        return std::make_unique<LambdaTerm>(
            LambdaTerm(_tokens, std::move(transformedVar)));
    }

    if (auto *pval = std::get_if<std::unique_ptr<LambdaAbstraction>>(&_value))
    {
        // Abstraction
        auto transformedAbs = (*pval)->ReduceToDeBruijnIndices(state, logger);

        if (!transformedAbs)
        {
            Logger::MaybeLogLine(logger, "ter: reduction failed");
            return {};
        }

        return std::make_unique<LambdaTerm>(
            LambdaTerm(_tokens, std::move(transformedAbs)));
    }

    if (auto *pval = std::get_if<std::unique_ptr<LambdaApplication>>(&_value))
    {
        // application
        auto transformedApp = (*pval)->ReduceToDeBruijnIndices(state, logger);

        if (!transformedApp)
        {
            Logger::MaybeLogLine(logger, "ter: reduction failed");
            return {};
        }

        return std::make_unique<LambdaTerm>(
            LambdaTerm(_tokens, std::move(transformedApp)));
    }

    // No variant match somehow?
    return {};
}

std::unique_ptr<LambdaTerm> LambdaTerm::ReduceToDeBruijnIndices(Logger &logger)
{
    std::unordered_map<std::string, int> freeVariables;
    std::unordered_map<std::string, int> boundVariables;

    DeBruijnIndexState state = {
        .freeVariables = freeVariables,
        .boundVariables = boundVariables,
    };

    std::optional<Logger> maybeLogger(logger);
    auto term = ReduceToDeBruijnIndices(state, maybeLogger);
    logger = maybeLogger.value();
    return term;
}
