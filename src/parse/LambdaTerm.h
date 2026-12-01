#ifndef JL_LAMBDATERM_H
#define JL_LAMBDATERM_H

#include "../lex/Token.h"
#include <optional>
#include <span>
#include <string>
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
    ParseFlags();
    // Copy from int: Note that cast-to-int is not implemented. This is an
    // intentional design choice to encourage callers to be aware of what they
    // are constructing.
    ParseFlags(int mask, const std::vector<ParseFlag> &flags = {});
    ParseFlags(ParseFlags &&) = default;
    ParseFlags(const ParseFlags &) = default;
    ParseFlags &operator=(ParseFlags &&) = default;
    ParseFlags &operator=(const ParseFlags &) = default;
    ~ParseFlags() = default;

    bool Test(ParseFlag flag) const;
    bool AreSet(std::vector<ParseFlag> flags);
    void Set(ParseFlag flag);
    void Set(const std::vector<ParseFlag> &flags);
    void Reset(ParseFlag flag);
    void Reset(const std::vector<ParseFlag> &flags);

  private:
    int _mask;
};

struct ParseLogMetadata
{
    int depth;        // Term depth when the line was logged
    ParseFlags flags; // Flags present when the line was logged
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
    LambdaTerm(std::span<Token> tokens);
    LambdaTerm(LambdaTerm &&) = default;
    LambdaTerm(const LambdaTerm &) = default;
    LambdaTerm &operator=(LambdaTerm &&) = default;
    LambdaTerm &operator=(const LambdaTerm &) = default;
    ~LambdaTerm() = default;

    // LambdaTerm and its derived classes must all implement ::FromTokens, and
    // there must be no dependencies between any of these implementations. For
    // this reason, ::FromTokens is always static.
    static std::optional<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

    operator std::string() const;

    size_t size() const { return _tokens.size(); }

  protected:
    // Protected because calls to this that aren't from a subclass's
    // ::FromTokens implementation should not be setting `depth`
    static std::optional<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, int depth, ParseLogger &logger,
               ParseFlags flags = ParseFlags(0));

  private:
    std::span<Token> _tokens;
    int _depth;
};

#endif
