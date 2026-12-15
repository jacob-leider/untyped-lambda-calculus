#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

class Token
{
  public:
    Token(Token &&) = default;
    Token(const Token &) = default;
    Token &operator=(Token &&) = default;
    Token &operator=(const Token &) = default;
    ~Token() = default;

    const std::string &type() const;

    const std::string &raw() const;

    operator std::string() const;

    static Token MakeEndToken();

    static Token MakeVariable(std::string name) { return {"var", name}; }

    bool IsEnd() const;

  protected:
    friend class Lexer; // Needs to be able to construct tokens as it pleases.
    friend class LambdaVariable; // Needs to construct variable tokens.
    Token(const std::string &tokenType, const std::string &raw);
    Token();

  private:
    std::string _raw;
    std::string _type;

    // TODO: Track the position in the input string as well. This could either
    // go in a "TokenMetadata" object held by the lexer, or simpy be a field in
    // this class.
};
