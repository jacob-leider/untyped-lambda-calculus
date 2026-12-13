#include "Token.h"
#include <string>

Token::Token(const std::string &tokenType, const std::string &raw)
    : _raw(raw), _type(tokenType)
{
}

Token::Token() : _raw("$"), _type("end") {}

const std::string &Token::type() const { return _type; }

const std::string &Token::raw() const { return _raw; }

Token::operator std::string() const
{
    return "\"" + raw() + "\" (" + type() + ")";
}

Token Token::MakeEndToken() { return {}; }

bool Token::IsEnd() const { return _type == "end"; }
