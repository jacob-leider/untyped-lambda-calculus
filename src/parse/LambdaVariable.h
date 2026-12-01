#ifndef JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
#define JL_LAMBDACALCULUS_LAMBDAVARIABLE_H

#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <optional>
#include <vector>

class LambdaVariable : public LambdaTerm
{
  public:
    LambdaVariable(std::span<Token> tokens);
    LambdaVariable(LambdaVariable &&) = default;
    LambdaVariable(const LambdaVariable &) = default;
    LambdaVariable &operator=(LambdaVariable &&) = default;
    LambdaVariable &operator=(const LambdaVariable &) = default;
    ~LambdaVariable() = default;

    static std::optional<LambdaVariable>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));
};

#endif // JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
