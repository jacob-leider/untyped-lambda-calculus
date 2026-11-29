#include <cstddef>

#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaTerm.h"
#include "LambdaVariable.h"

std::optional<LambdaTerm> LambdaTerm::FromTokens(const std::span<Token> &tokens,
                                                 int depth, int flags)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try term\n";

    int sharedFlags = 0;
    if (parserFlagIsSet(flags, ParserFlag::MustConsumeAllTokens))
    {
        sharedFlags =
            setParserFlag(sharedFlags, ParserFlag::MustConsumeAllTokens);
    }

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens.subspan(0, 1), depth + 1,
                                          flags = sharedFlags);
    if (var.has_value())
    {
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(var.value())
                  << '\n';
        return var;
    }

    // Try as absraction
    // E -> λV.E
    auto abs =
        LambdaAbstraction::FromTokens(tokens, depth + 1, flags = sharedFlags);
    if (abs.has_value())
    {
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(abs.value())
                  << '\n';
        return abs;
    }

    // Try as application
    // E -> (E E)
    auto app =
        LambdaApplication::FromTokens(tokens, depth + 1, flags = sharedFlags);
    if (app.has_value())
    {
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(app.value())
                  << '\n';
        return app;
    }

    return {std::nullopt};
}
