#ifndef JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
#define JL_LAMBDACALCULUS_LAMBDAVARIABLE_H

#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <string>

class LambdaVariable : public LambdaTerm
{
  public:
    LambdaVariable(std::span<Token> tokens, int depth)
        : LambdaTerm(tokens, depth)
    {
    }

    static std::optional<LambdaVariable>
    FromTokens(const std::span<Token> &tokens, int depth);

    LambdaVariable(LambdaVariable &&) = default;
    LambdaVariable(const LambdaVariable &) = default;
    LambdaVariable &operator=(LambdaVariable &&) = default;
    LambdaVariable &operator=(const LambdaVariable &) = default;
    ~LambdaVariable() = default;

  private:
    std::string _name;
};

#endif // JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
