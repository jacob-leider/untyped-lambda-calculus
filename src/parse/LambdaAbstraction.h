#pragma once

#include "../helpers/Logger.h"
#include "../lex/Token.h"
#include "LambdaVariable.h"
#include "Term.h"
#include <memory>

class LambdaTerm;

class LambdaAbstraction : public Term
{
  public:
    LambdaAbstraction(std::unique_ptr<LambdaVariable> parameter,
                      std::unique_ptr<LambdaTerm> body,
                      std::span<Token> tokens);
    LambdaAbstraction(LambdaAbstraction &&) = default;
    LambdaAbstraction(const LambdaAbstraction &) = delete;
    LambdaAbstraction &operator=(LambdaAbstraction &&) = default;
    LambdaAbstraction &operator=(const LambdaAbstraction &) = delete;
    ~LambdaAbstraction() = default;

    static std::optional<std::unique_ptr<LambdaAbstraction>>
    FromTokens(const std::span<Token> &tokens, int depth, Logger &logger,
               Flags flags = Flags(0));

  private:
    std::unique_ptr<LambdaVariable> _parameter;
    std::unique_ptr<LambdaTerm> _body;
};
