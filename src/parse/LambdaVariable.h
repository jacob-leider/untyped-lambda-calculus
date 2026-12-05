#pragma once

#include "../helpers/Flags.h"
#include "../helpers/Logger.h"
#include "../lex/Token.h"
#include "Term.h"
#include <memory>
#include <optional>
#include <vector>

class LambdaVariable : public Term
{
  public:
    LambdaVariable(std::span<Token> tokens);
    LambdaVariable(LambdaVariable &&) = default;
    LambdaVariable(const LambdaVariable &) = default;
    LambdaVariable &operator=(LambdaVariable &&) = default;
    LambdaVariable &operator=(const LambdaVariable &) = default;
    ~LambdaVariable() = default;

    static std::optional<std::unique_ptr<LambdaVariable>>
    FromTokens(const std::span<Token> &tokens, int depth, Logger &logger,
               Flags flags = Flags(0));
};
