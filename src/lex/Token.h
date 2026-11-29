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
        Name,
        LParen,
        RParen,
        Lambda,
        Dot,
        Space,
    };

    static std::optional<Token> Consume(const std::string &str, size_t &pos);

    Type type() const { return _type; }

    operator std::string() const { return _raw; }

  protected:
    Token(const std::string &raw);

  private:
    std::string _raw;
    Type _type;
};

#endif // JL_LAMBDACALCULUS_TOKEN_H
