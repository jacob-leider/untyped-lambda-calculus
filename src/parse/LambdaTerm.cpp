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

std::optional<std::unique_ptr<LambdaTerm>>
LambdaTerm::FromTokens(const std::span<Token> &tokens, Logger &logger,
                       Flags flags)
{
    return FromTokens(tokens, 0, logger, flags);
}

static std::optional<std::unique_ptr<LambdaTerm>>
checkForEndAndReturn(LambdaTerm term, const std::span<Token> &tokens,
                     Logger &logger, Flags flags)
{
    if (flags.Test(MustConsumeAllTokens) &&
        (!tokens.empty() && !tokens[0].IsEnd()))
    {
        logger.Log("ter: failed - expected end, encountered " +
                   (!tokens.empty() ? tokens[0].type() : "<EOF>"));
        return {std::nullopt};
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

std::optional<std::unique_ptr<LambdaTerm>>
LambdaTerm::FromTokens(const std::span<Token> &tokens, int depth,
                       Logger &logger, Flags flags)
{
    size_t pos = 0;

    logger.Log("ter: enter");

    Flags sharedFlags;
    if (flags.Test(ParseFlag::MustConsumeAllTokens))
    {
        sharedFlags.Set(MustConsumeAllTokens);
    }

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens, depth + 1, logger,
                                          flags = sharedFlags);
    if (var.has_value())
    {
        logger.Log("ter: constructed - " + std::string((*var.value())));

        pos += var.value()->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(
            LambdaTerm(usedToks, std::move(var.value())), remainingToks, logger,
            flags);
    }

    // Try as absraction
    // E -> λV.E
    auto abs = LambdaAbstraction::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (abs.has_value())
    {
        logger.Log("ter: constructed - " + std::string(*abs.value()));

        pos += abs.value()->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(
            LambdaTerm(usedToks, std::move(abs.value())), remainingToks, logger,
            flags);
    }

    // Try as application
    // E -> (E E)
    auto app = LambdaApplication::FromTokens(tokens, depth + 1, logger,
                                             flags = sharedFlags);
    if (app.has_value())
    {
        logger.Log("ter: constructed - " + std::string(*app.value()));

        pos += app.value()->size();
        auto usedToks = tokens.subspan(0, pos);
        auto remainingToks = tokens.subspan(pos);

        return checkForEndAndReturn(
            LambdaTerm(usedToks, std::move(app.value())), remainingToks, logger,
            flags);
    }

    logger.Log("ter: failed - no match");

    return {std::nullopt};
}
