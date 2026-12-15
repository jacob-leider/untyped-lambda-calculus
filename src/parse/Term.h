#pragma once

#include "../lex/Token.h"
#include <optional>
#include <span>
#include <vector>

/// Base parse term class.
///
/// This should theoretically be an abstract class (hence
/// the virtual destructor) as there is really never a reason to instantiate it,
/// but I haven't found any instance method that could be purely virtual yet.
///
/// The overall goal here is to move this framework towards being a parser
/// generator, saving different stages along the way so the framework supports a
/// range of levels of automation for creating parsers.

class Term
{
  public:
    Term(std::span<const Token> tokens);
    Term(Term &&) = default;
    Term(const Term &) = default;
    Term &operator=(Term &&) = default;
    Term &operator=(const Term &) = default;
    virtual ~Term() = default;

    operator std::string() const;

    size_t size();

  protected:
    Term(std::vector<Token> tokens);
    // TODO: Make a few more of these, (e.g. MakeConstructionLog,
    // MakeNoneMatchedLog).
    static std::string MakeFailureLog(const std::string &expected,
                                      std::optional<const Token> encountered);
    static std::string MakeFailureLog(const std::string &expected,
                                      std::span<const Token> tokens,
                                      size_t pos);

    // Optionally own the token sequence. TODO: Explain why
    std::optional<std::vector<Token>> _tokens;
    // Point to a token span. We may or may not own it.
    std::span<const Token> _tokensSpan;
};
