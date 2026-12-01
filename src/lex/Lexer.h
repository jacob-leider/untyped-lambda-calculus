#ifndef JL_LAMBDACALCULUS_LEXER_H
#define JL_LAMBDACALCULUS_LEXER_H

#include "Token.h"
#include <iostream>
#include <optional>
#include <regex>
#include <string>
#include <vector>

// TODO: Put this in a namespace. I agree (with myself) that there is basically
// no point in a `Lexer` object at this point, but that is no excuse for this to
// be a top-level name.
std::optional<std::vector<Token>> tokenize(const std::string &input);

#include <vector>

#endif
