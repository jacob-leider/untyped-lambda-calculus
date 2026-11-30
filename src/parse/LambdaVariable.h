#ifndef JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
#define JL_LAMBDACALCULUS_LAMBDAVARIABLE_H

#include "../lex/Token.h"
#include "LambdaTerm.h"
#include <stdexcept>
#include <string>

class LambdaVariable : public LambdaTerm
{
  public:
    LambdaVariable(std::span<Token> tokens, int depth, ParseLogger &logger,
                   ParseFlags flags = ParseFlags(0))
        : LambdaTerm(tokens, depth, logger, flags)
    {
        if (tokens.size() != 1)
        {
            throw std::runtime_error("tried to construct a lambda variable "
                                     "with more than one token");
        }
    }

    static std::optional<LambdaVariable>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

    LambdaVariable(LambdaVariable &&) = default;
    LambdaVariable(const LambdaVariable &) = default;
    LambdaVariable &operator=(LambdaVariable &&) = default;
    LambdaVariable &operator=(const LambdaVariable &) = default;
    ~LambdaVariable() = default;

  private:
    std::string _name;
};

#endif // JL_LAMBDACALCULUS_LAMBDAVARIABLE_H
