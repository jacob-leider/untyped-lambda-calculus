#ifndef JL_LAMBDACALCULUS_LEXER_H
#define JL_LAMBDACALCULUS_LEXER_H

#include "Token.h"
#include <iostream>
#include <optional>
#include <regex>
#include <string>
#include <vector>

std::optional<std::vector<Token>> tokenize(const std::string &input);

#include <vector>

#endif
