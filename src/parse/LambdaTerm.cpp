#include "LambdaTerm.h"

LambdaTerm::LambdaTerm(std::span<Token> tokens) : _tokens(tokens) {}

LambdaTerm::operator std::string() const
{
    std::string out;
    for (const auto &tok : _tokens)
    {
        out += std::string(tok);
    }
    return out;
}

// Default: no flags set
ParseFlags::ParseFlags() : ParseFlags(0) {}

// Copy from int: Note that cast-to-int is not implemented. This is an
// intentional design choice to encourage callers to be aware of what they
// are constructing.
ParseFlags::ParseFlags(int mask, const std::vector<ParseFlag> &flags)
    : _mask(mask)
{
    Set(flags);
}

bool ParseFlags::Test(ParseFlag flag) const { return (_mask & flag) != 0; }

bool ParseFlags::AreSet(std::vector<ParseFlag> flags)
{
    return std::ranges::any_of(flags,
                               [this](const auto &flag) { return Test(flag); });
}

void ParseFlags::Set(ParseFlag flag) { _mask |= flag; }

void ParseFlags::Set(const std::vector<ParseFlag> &flags)
{
    std::ranges::for_each(flags, [this](const auto &flag) { Set(flag); });
}

void ParseFlags::Reset(ParseFlag flag) { _mask &= (~flag); }

void ParseFlags::Reset(const std::vector<ParseFlag> &flags)
{
    std::ranges::for_each(flags, [this](const auto &flag) { Reset(flag); });
}
