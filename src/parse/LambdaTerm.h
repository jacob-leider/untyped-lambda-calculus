#ifndef JL_LAMBDATERM_H
#define JL_LAMBDATERM_H

#include "../lex/Token.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

/// Base class for lambda terms. ::FromTokens implements an LL(k)-parser. Though
/// `k` is small, it may change as I build on the current implementation, so I
/// will not commit to bounds on the number of lookahead tokens.
///
/// To parse a (sub) term is to apply the following 3 steps to a sequence of
/// tokens:
///   1. Set parse flags
///   2. Pass the sequence to the term's ::FromTokens implementation. If
///      ::FromTokens fails, return null. If we don't want to keep it, manually
///      parse the sequence.
///   3. Advance the position variable `pos` by the size of the newly
///      constructed subterm

enum ParseFlag : uint8_t // whatever shuts clangd up
{
    MustConsumeAllTokens = 1
        << 0, // this will make sense when more values are added
};

class ParseFlags
{
  public:
    // Default: no flags set
    ParseFlags() : _mask(0) {}
    // Copy from int: Note that cast-to-int is not implemented. This is an
    // intentional design choice to encourage callers to be aware of what they
    // are constructing.
    ParseFlags(int mask) : _mask(mask) {}
    // List of flags
    ParseFlags(std::vector<ParseFlag> flags) : ParseFlags() { Set(flags); }
    // Mask + flags
    ParseFlags(int mask, std::vector<ParseFlag> flags) : ParseFlags(mask)
    {
        Set(flags);
    }

    ParseFlags(ParseFlags &&) = default;
    ParseFlags(const ParseFlags &) = default;
    ParseFlags &operator=(ParseFlags &&) = default;
    ParseFlags &operator=(const ParseFlags &) = default;
    ~ParseFlags() = default;

    bool IsSet(ParseFlag flag) const { return (_mask & flag) != 0; }

    bool AreSet(std::vector<ParseFlag> flags)
    {
        return std::ranges::any_of(flags, [this](const auto &flag)
                                   { return IsSet(flag); });
    }

    void Set(ParseFlag flag) { _mask |= flag; }

    void Set(const std::vector<ParseFlag> &flags)
    {
        std::ranges::for_each(flags, [this](const auto &flag) { Set(flag); });
    }

    void Reset(ParseFlag flag) { _mask &= (~flag); }

    void Reset(const std::vector<ParseFlag> &flags)
    {
        std::ranges::for_each(flags, [this](const auto &flag) { Reset(flag); });
    }

  private:
    int _mask;
};

// TODO: ParseLogMetadata and LambdaTerm share a lot of redundant information.
// Work out a way to factor this out.
struct ParseLogMetadata
{
    int depth;        // Term depth when the line was logged
    ParseFlags flags; // Flags present when the line was logged
    ;
};

class ParseLogger
{
  public:
    ParseLogger() = default;
    ParseLogger(ParseLogger &&) = default;
    ParseLogger(const ParseLogger &) = default;
    ParseLogger &operator=(ParseLogger &&) = default;
    ParseLogger &operator=(const ParseLogger &) = default;
    ~ParseLogger() = default;

    struct LogLine
    {
        std::string plainText;
        ParseLogMetadata metadata;
    };

    void Log(std::string line, ParseLogMetadata metadata)
    {
        Log({
            .plainText = std::move(line),
            .metadata = metadata,
        });
    }

    void Log(const LogLine &logLine) { _lines.push_back(logLine); }

    const std::vector<LogLine> &GetLogLines() const { return _lines; }

  private:
    std::vector<LogLine> _lines;
};

class LambdaTerm
{
  public:
    LambdaTerm(std::span<Token> tokens, int depth, ParseLogger &logger,
               ParseFlags flags);
    LambdaTerm(LambdaTerm &&) = default;
    LambdaTerm(const LambdaTerm &) = default;
    LambdaTerm &operator=(LambdaTerm &&) = default;
    LambdaTerm &operator=(const LambdaTerm &) = default;
    ~LambdaTerm() = default;

    // LambdaTerm and its derived classes must all implement ::FromTokens, and
    // there must be no dependencies between any of these implementations. For
    // this reason, ::FromTokens is always static.
    static std::optional<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

    static std::optional<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, ParseFlags flags = ParseFlags(0))
    {
        int depth = 0;
        ParseLogger logger{};
        return FromTokens(tokens, depth, logger, flags);
    }

    operator std::string() const;

    size_t size() const { return _tokens.size(); }

    auto GetLogLines() { return _logger.GetLogLines(); }

  private:
    std::span<Token> _tokens;
    int _depth;
    ParseLogger _logger;
    ParseFlags _flags;
};

#endif
