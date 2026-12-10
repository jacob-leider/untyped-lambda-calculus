#pragma once

#include "../helpers/Flags.h"
#include "../helpers/Logger.h"
#include "../lex/Token.h"
#include "Term.h"
#include <memory>
#include <string>

class LambdaTerm;
class LambdaVariable;
struct DeBruijnIndexState;

class LambdaAbstraction : public Term
{
  public:
    LambdaAbstraction(std::unique_ptr<LambdaVariable> parameter,
                      std::unique_ptr<LambdaTerm> body, std::span<Token> tokens,
                      bool debruijnIndexNotation = false);

    LambdaAbstraction(LambdaAbstraction &&) = default;
    LambdaAbstraction(const LambdaAbstraction &) = delete;
    LambdaAbstraction &operator=(LambdaAbstraction &&) = delete;
    LambdaAbstraction &operator=(const LambdaAbstraction &) = delete;
    ~LambdaAbstraction() = default;

    static std::unique_ptr<LambdaAbstraction>
    FromTokens(const std::span<Token> &tokens, int depth,
               std::optional<Logger> &logger, Flags flags = Flags(0));

    std::unique_ptr<LambdaAbstraction>
    ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                            std::optional<Logger> &logger);

    operator std::string();

    std::string to_string();

  private:
    std::unique_ptr<LambdaVariable> _parameter;
    std::unique_ptr<LambdaTerm> _body;

    /// Whether the parameter is implicit
    const bool _debruijnIndexNotation;
};
