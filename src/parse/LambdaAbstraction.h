#ifndef JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H
#define JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H

#include "../lex/Token.h"
#include "LambdaTerm.h"
#include "LambdaVariable.h"

class LambdaAbstraction : public LambdaTerm
{
  public:
    LambdaAbstraction(LambdaVariable parameter, LambdaTerm body,
                      std::span<Token> tokens, int depth)
        : LambdaTerm(tokens, depth), _parameter(std::move(parameter)),
          _body(body)
    {
    }

    static std::optional<LambdaAbstraction>
    FromTokens(const std::span<Token> &tokens, int depth, int flags = 0);

    LambdaAbstraction(LambdaAbstraction &&) = default;
    LambdaAbstraction(const LambdaAbstraction &) = default;
    LambdaAbstraction &operator=(LambdaAbstraction &&) = default;
    LambdaAbstraction &operator=(const LambdaAbstraction &) = default;
    ~LambdaAbstraction() = default;

  private:
    LambdaVariable _parameter;
    LambdaTerm _body;
};

#endif // JL_LAMBDACALCULUS_LAMBDAABSTRACTION_H
