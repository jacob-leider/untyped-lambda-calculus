#ifndef JL_LAMBDATERM_H
#define JL_LAMBDATERM_H

#include "../lex/Token.h"
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

class LambdaTerm
{
  public:
    LambdaTerm(std::span<Token> tokens, int depth);
    LambdaTerm(LambdaTerm &&) = default;
    LambdaTerm(const LambdaTerm &) = default;
    LambdaTerm &operator=(LambdaTerm &&) = default;
    LambdaTerm &operator=(const LambdaTerm &) = default;
    ~LambdaTerm() = default;

    static std::optional<LambdaTerm> FromTokens(const std::span<Token> &tokens,
                                                size_t &pos, int depth);

    static std::optional<LambdaTerm> FromTokens(const std::span<Token> &tokens,
                                                size_t &pos)
    {
        return FromTokens(tokens, pos, 0);
    }

    operator std::string() const;

    size_t size() const { return _tokens.size(); }

  private:
    std::span<Token> _tokens;

    int _depth;
};

#endif
