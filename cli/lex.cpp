#include "lex.h"
#include "../src/helpers/Flags.h"
#include "../src/lex/untypedlambdacalculus.h"
#include "ProgramState.h"
#include "format.h"
#include <utility>

void printLexerOutput(const std::vector<Token> &tokens)
{
    int lineCount = 1;
    for (const auto &token : tokens)
    {
        printLine(formatLine(std::format(
            "{:<5}{}", std::to_string(lineCount) + ".", std::string(token))));
        lineCount++;
    }
}

/// Output params: `tokens`
int doTokenization(ProgramState &programState)
{
    auto &commandLineArgs = programState.commandLineArgs;

    printLine(formatHeader1("Phase: Lex"));

    const auto &input = programState.rawInput;

    Flags lexFlags;
    if (commandLineArgs.strict != 0)
    {
        lexFlags.Set(AppendEndToken);
    }

    Lexer lexer(UntypedLambdaCalculusTokens());
    auto tokensMaybe = lexer.Tokenize(input, lexFlags);

    bool lexerPassed = tokensMaybe.has_value();
    printLine(formatHeader2(lexerPassed
                                ? "Status: success - Tokenization succeeded"
                                : "Status: failure - Tokenization failed"));

    printLine(formatHeader2(
        "(!) Note: Lexer currently does not record a trace. --show-lex-trace "
        "determines whether the output token sequence is shown. Nothing is "
        "printed on failure."));

    // If lexer failed, `tokens.value()` is nullopt, so don't try to iterate
    // over it.
    if (lexerPassed && commandLineArgs.traceFlags.lex != 0)
    {
        printLine(formatHeader2("Output:")); // TODO: Re-title
        printLexerOutput(tokensMaybe.value());
    }

    if (lexerPassed)
    {
        programState.tokens = {std::move(tokensMaybe.value())};
        return 0;
    }

    // Lexing failed

    printLine(formatHeader2("Exiting..."));
    return 1;
}
