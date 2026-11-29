#include <cstddef>

#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaTerm.h"
#include "LambdaVariable.h"

std::optional<LambdaTerm> LambdaTerm::FromTokens(const std::span<Token> &tokens,
                                                 size_t &pos, int depth)
{
    std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
              << "Try term\n";

    // Try as variable
    // E -> V
    auto var = LambdaVariable::FromTokens(tokens.subspan(pos, 1), depth + 1);
    if (var.has_value())
    {
        pos++; // Still doesn't set `pos`
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(var.value())
                  << '\n';
        return var;
    }

    // Try as absraction
    // E -> λV.E
    auto abs = LambdaAbstraction::FromTokens(tokens, pos, depth + 1);
    if (abs.has_value())
    {
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(abs.value())
                  << '\n';
        return abs;
    }

    // Try as application
    // E -> (E E)
    auto app = LambdaApplication::FromTokens(tokens, pos, depth + 1);
    if (app.has_value())
    {
        std::cout << std::string(static_cast<size_t>(4 * depth), ' ')
                  << "ter - constructed (ter): " << std::string(app.value())
                  << '\n';
        return app;
    }

    // If none of the `parse*` functions above passed, they all reset `pos`.
    return {std::nullopt};
}
