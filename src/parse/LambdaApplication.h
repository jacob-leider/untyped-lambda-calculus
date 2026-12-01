#ifndef JL_LAMBDACALCULUS_LAMBDAAPPLICATION_H
#define JL_LAMBDACALCULUS_LAMBDAAPPLICATION_H

#include "../lex/Token.h"
#include "LambdaTerm.h"

class LambdaApplication : public LambdaTerm
{
  public:
    LambdaApplication(LambdaTerm function, LambdaTerm applicand,
                      std::span<Token> tokens);
    LambdaApplication(LambdaApplication &&) = default;
    LambdaApplication(const LambdaApplication &) = default;
    LambdaApplication &operator=(LambdaApplication &&) = default;
    LambdaApplication &operator=(const LambdaApplication &) = default;
    ~LambdaApplication() = default;

    static std::optional<LambdaApplication>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

  private:
    LambdaTerm _function;
    LambdaTerm _applicand;
};

#endif // JL_LAMBDACALCULUS_LAMBDAAPPLICATION_H
