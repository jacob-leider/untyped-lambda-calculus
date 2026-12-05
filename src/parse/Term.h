#pragma once

#include "../lex/Token.h"
#include <span>

class Term
{
  public:
    Term(std::span<Token> tokens);
    Term(Term &&) = default;
    Term(const Term &) = default;
    Term &operator=(Term &&) = default;
    Term &operator=(const Term &) = default;
    ~Term() = default;

    operator std::string() const;

    size_t size();

  protected:
    std::span<Token> _tokens;
};
