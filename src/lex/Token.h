#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#ifndef JL_LAMBDACALCULUS_TOKEN_H
#define JL_LAMBDACALCULUS_TOKEN_H

class Token
{
  public:
    Token(Token &&) = default;
    Token(const Token &) = default;
    Token &operator=(Token &&) = default;
    Token &operator=(const Token &) = default;
    ~Token() = default;

    enum Type
    {
        Name,   // Variable name (e.g. "x")
        LParen, // "("
        RParen, // ")"
        Lam,    // "λ"
        Dot,    // "."
        Space,  // " "
        End,    // End of sequence
    };

    static std::optional<Token> Consume(const std::string &str, size_t &pos);

    Type type() const { return _type; }

    operator std::string() const { return _raw; }

    static Token MakeEndToken() { return {}; }

  protected:
    Token(const std::string &raw);
    Token();

  private:
    std::string _raw;
    Type _type;
};

#endif // JL_LAMBDACALCULUS_TOKEN_H
