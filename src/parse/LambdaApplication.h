#pragma once

#include "../helpers/Flags.h"
#include "../helpers/Logger.h"
#include "../lex/Token.h"
#include "LambdaTerm.h"
#include "Term.h"
#include <memory>
#include <string>

class LambdaTerm;

class LambdaApplication : public Term
{
  public:
    LambdaApplication(std::unique_ptr<LambdaTerm> function,
                      std::unique_ptr<LambdaTerm> applicand,
                      std::span<Token> tokens);
    LambdaApplication(LambdaApplication &&) = default;
    LambdaApplication(const LambdaApplication &) = delete;
    LambdaApplication &operator=(LambdaApplication &&) = default;
    LambdaApplication &operator=(const LambdaApplication &) = delete;
    ~LambdaApplication() = default;

    static std::unique_ptr<LambdaApplication>
    FromTokens(const std::span<Token> &tokens, int depth,
               std::optional<Logger> &logger, Flags flags = Flags(0));

    std::unique_ptr<LambdaApplication>
    ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                            std::optional<Logger> &logger);

    operator std::string();

  private:
    std::unique_ptr<LambdaTerm> _function;
    std::unique_ptr<LambdaTerm> _applicand;
};
