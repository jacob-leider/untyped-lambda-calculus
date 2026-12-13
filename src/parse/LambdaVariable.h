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
#include <utility>
#include <vector>

class LambdaVariable : public Term
{
  public:
    LambdaVariable(std::span<const Token> tokens);
    LambdaVariable(LambdaVariable &&) = default;
    // Copy constructors deleted for now since these can own the token sequences
    // their spans point at.
    // TODO: Implement copy constructors that copy the
    // underlying token sequences.
    LambdaVariable(const LambdaVariable &) = delete;
    LambdaVariable &operator=(LambdaVariable &&) = delete;
    LambdaVariable &operator=(const LambdaVariable &) = delete;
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
    LambdaVariable(std::vector<Token> tokens);
    void Init();

    static std::unique_ptr<LambdaVariable> FromName(std::string name);

    std::string _name;
};
