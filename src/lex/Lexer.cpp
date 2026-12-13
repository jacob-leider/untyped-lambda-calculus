#include "Lexer.h"
#include <iostream>
#include <optional>
#include <regex>
#include <string>
#include <vector>

Lexer::Lexer(const std::vector<TokenInfo> &tokenSpecs)
{
    _tokenSpecs.reserve(tokenSpecs.size());
    for (const auto &tokenInfo : tokenSpecs)
    {
        auto compiledRegex = std::regex(tokenInfo.pattern);
        _tokenSpecs.emplace_back(tokenInfo, compiledRegex);
    }
}

std::optional<std::vector<Token>> Lexer::Tokenize(const std::string &input,
                                                  Flags flags)
{
    std::vector<Token> tokens;
    size_t pos = 0;
    while (pos < input.size())
    {
        // 1. Move to the next non-whitespace character. Whitespace characters
        // are ignored.
        pos = input.find_first_not_of(" \t\n\r\f\v", pos);

        // 2. Try to match any token.
        static auto flags = std::regex_constants::match_continuous;
        std::smatch match;

        size_t index = 0;
        for (const auto &info : _tokenSpecs)
        {
            if (std::regex_search(input.cbegin() + static_cast<long>(pos),
                                  input.cend(), match, info.compiledRegex,
                                  flags))
            {
                // Accept first match
                break;
            }

            index++;
        }

        // If we didn't match anything, we've failed.
        if (_tokenSpecs.size() <= index)
        {
            std::cout << "Unexpected character sequence '" << input[pos]
                      << "...' at position " << pos << '\n';
            // TODO: Point to the position in the error output
            return {std::nullopt};
        }

        auto matchRaw = match.str(0);
        auto matchedSize = matchRaw.size();

        if (matchedSize == 0)
        {
            // TODO: Point to the position in the error output
            // TODO: Put this in a logger or error message rather than printing
            // to stdout.
            std::cout << "Matched an empty string. Patterns cannot match empty "
                         "strings to ensure lexing will terminate.";
            std::cout << "- Name: " << _tokenSpecs[index].info.name << '\n';
            std::cout << "- Pattern: " << _tokenSpecs[index].info.pattern
                      << '\n';
            return {std::nullopt};
        }

        // We didn't fail. Construct a token.
        auto tok = Token(_tokenSpecs[index].info.name, match.str(0));

        tokens.push_back(tok);

        // Advance.
        pos += matchedSize;
    }

    if (flags.Test(AppendEndToken))
    {
        tokens.push_back(Token::MakeEndToken());
    }

    return tokens;
}
