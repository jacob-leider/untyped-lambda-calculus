#pragma once

#include "../helpers/Flags.h"
#include "../helpers/Logger.h"
#include "../lex/Token.h"

#include "LambdaTerm.h"
#include "Term.h"
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class LambdaVariable : public Term
{
  public:
    LambdaVariable(std::span<const Token> tokens);
    LambdaVariable(LambdaVariable &&) = default;
    LambdaVariable(const LambdaVariable &) = default;
    LambdaVariable &operator=(LambdaVariable &&) = default;
    LambdaVariable &operator=(const LambdaVariable &) = default;
    ~LambdaVariable() = default;

    static std::unique_ptr<LambdaVariable>
    FromTokens(std::span<const Token> tokens, int depth, Logger &logger,
               Flags flags = Flags(0));

    std::unique_ptr<LambdaVariable>
    ReduceToDeBruijnIndices(DeBruijnIndexState &state, Logger &logger);

    // TODO: Do we want to copy this or return a const reference?
    std::string name();

    operator std::string();

  private:
    std::string _name;
};
