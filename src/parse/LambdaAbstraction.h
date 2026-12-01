#ifndef JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H
#define JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H

#include "../lex/Token.h"
#include "LambdaTerm.h"
#include "LambdaVariable.h"

class LambdaAbstraction : public LambdaTerm
{
  public:
    LambdaAbstraction(LambdaVariable parameter, LambdaTerm body,
                      std::span<Token> tokens);
    LambdaAbstraction(LambdaAbstraction &&) = default;
    LambdaAbstraction(const LambdaAbstraction &) = default;
    LambdaAbstraction &operator=(LambdaAbstraction &&) = default;
    LambdaAbstraction &operator=(const LambdaAbstraction &) = default;
    ~LambdaAbstraction() = default;

    static std::optional<LambdaAbstraction>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

  private:
    LambdaVariable _parameter;
    LambdaTerm _body;
};

#endif // JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H
