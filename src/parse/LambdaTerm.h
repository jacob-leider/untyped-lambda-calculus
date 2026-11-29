#ifndef JL_LAMBDATERM_H
#define JL_LAMBDATERM_H

#include "../lex/Token.h"
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

/// Parsing a term is simple. For each subterm,
/// 1. Set the appropriate parser flags
/// 2. Call the term's ::FromTokens implementation (or manually parse in a few
/// special cases) If ::FromTokens fails, return null.
/// 3. Advance the position variable `pos` by the size of the newly constructed
/// subterm

enum ParserFlag : uint8_t // whatever shuts clangd up
{
    MustConsumeAllTokens = 1 << 0,
};

inline bool parserFlagIsSet(int mask, ParserFlag flag)
{
    return (mask & flag) != 0;
}

inline int setParserFlag(int mask, ParserFlag flag) { return mask | flag; }

inline int resetParserFlag(int mask, ParserFlag flag) { return mask & (~flag); }

class LambdaTerm
{
  public:
    LambdaTerm(std::span<Token> tokens, int depth);
    LambdaTerm(LambdaTerm &&) = default;
    LambdaTerm(const LambdaTerm &) = default;
    LambdaTerm &operator=(LambdaTerm &&) = default;
    LambdaTerm &operator=(const LambdaTerm &) = default;
    ~LambdaTerm() = default;

    // LambdaTerm and its derived classes must all implement ::FromTokens, and
    // there must be no dependencies between any of these implementations. For
    // this reason, ::FromTokens is always static.
    static std::optional<LambdaTerm> FromTokens(const std::span<Token> &tokens,
                                                int depth, int flags = 0);

    static std::optional<LambdaTerm> FromTokens(const std::span<Token> &tokens,
                                                int flags = 0)
    {
        return FromTokens(tokens, 0, flags);
    }

    operator std::string() const;

    size_t size() const { return _tokens.size(); }

  private:
    std::span<Token> _tokens;

    int _depth;
};

#endif
