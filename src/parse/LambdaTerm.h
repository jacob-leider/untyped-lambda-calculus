#pragma once

#include "../helpers/Flags.h"
#include "../helpers/Logger.h"
#include "../lex/Token.h"
#include "LambdaAbstraction.h"
#include "LambdaApplication.h"
#include "LambdaVariable.h"

#include "Term.h"
#include <iostream>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

// Helper to combine multiple lambdas into one visitor
template <class... Ts> struct overloaded : Ts...
{
    using Ts::operator()...;
};

// Deduction guide (required in C++17, optional in C++20+)
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

// TODO: STOP USING OPTIONAL WITH UNIQUE PTRS YOU MORON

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

struct DeBruijnIndexState
{
    std::unordered_map<std::string, int> freeVariables;
    std::unordered_map<std::string, int> boundVariables;
};

class LambdaAbstraction;
class LambdaApplication;

/// TODO:
/// LambdaTerm needs to store LambdaVariable, LambdaAbstraction and
/// LambdaApplication instances; LambdaAbstraction and LambdaApplication need to
/// store LambdaTerm isntances. The only way to do this in c++ is to have the
/// members be pointers.

enum ParseFlag : uint8_t // whatever shuts clangd up
{
    MustConsumeAllTokens = 1
        << 0, // this will make sense when more values are added
};

class LambdaTerm : public Term
{
  public:
    LambdaTerm(std::span<Token> tokens);
    LambdaTerm(LambdaTerm &&) = default;
    LambdaTerm(const LambdaTerm &) = delete;
    LambdaTerm &operator=(LambdaTerm &&) = default;
    LambdaTerm &operator=(const LambdaTerm &) = delete;
    ~LambdaTerm() = default;

    // LambdaTerm and its derived classes must all implement ::FromTokens, and
    // there must be no dependencies between any of these implementations. For
    // this reason, ::FromTokens is always static.
    //
    // Note on optional<Logger>&: To members of the c++ community that couldn't
    // agree on the semantics of optional references, curse you all. This could
    // have been so simple. No our callers can sabotage us.
    static std::unique_ptr<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, Logger &logger,
               Flags flags = Flags(0));

    static std::unique_ptr<LambdaTerm>
    FromTokens(const std::span<Token> &tokens, int depth,
               std::optional<Logger> &logger, Flags flags = Flags(0));

    template <class T> std::string func(T obj)
    {
        return obj.ReduceToDeBruijnIndices({});
    }

    operator std::string();

    std::variant<std::unique_ptr<LambdaVariable>,
                 std::unique_ptr<LambdaAbstraction>,
                 std::unique_ptr<LambdaApplication>>
        _value;

    std::unique_ptr<LambdaTerm> ReduceToDeBruijnIndices(Logger &logger);

    std::unique_ptr<LambdaTerm>
    ReduceToDeBruijnIndices(DeBruijnIndexState &state,
                            std::optional<Logger> &logger);

  protected:
    LambdaTerm(std::span<Token> tokens,
               std::variant<std::unique_ptr<LambdaVariable>,
                            std::unique_ptr<LambdaAbstraction>,
                            std::unique_ptr<LambdaApplication>>
                   value)
        : Term(tokens), _value(std::move(value))
    {
    }
};
