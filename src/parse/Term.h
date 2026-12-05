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
    // TODO: Make a few more of these, (e.g. MakeConstructionLog,
    // MakeNoneMatchedLog).
    static std::string MakeFailureLog(std::string expected,
                                      std::optional<Token> encountered);
    static std::string MakeFailureLog(std::string expected,
                                      std::span<Token> tokens, size_t pos);
    std::span<Token> _tokens;
};
