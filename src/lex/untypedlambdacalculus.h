
#include "Lexer.h"
#include "Token.h"
#include <array>
#include <vector>

static TokenInfo VarToken()
{
    return {
        .pattern = "[a-z]+",
        .name = "var",
    };
}

static TokenInfo LamToken()
{
    return {
        .pattern = "λ",
        .name = "lambda",
    };
}

static TokenInfo DotToken()
{
    return {
        .pattern = "\\.",
        .name = "dot",
    };
}

static TokenInfo LParenToken()
{
    return {
        .pattern = "\\(",
        .name = "lparen",
    };
}

static TokenInfo RParenToken()
{
    return {
        .pattern = "\\)",
        .name = "rparen",
    };
}

static TokenInfo SpaceToken()
{
    return {
        .pattern = " ",
        .name = "space",
    };
}

auto UntypedLambdaCalculusTokens()
{
    return std::vector{
        VarToken(),    LamToken(),    DotToken(),
        LParenToken(), RParenToken(), SpaceToken(),
    };
}
