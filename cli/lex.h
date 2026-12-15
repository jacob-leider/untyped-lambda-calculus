#pragma once

#include <vector>

#include "../src/lex/Token.h"
#include "ProgramState.h"
#include "args.h"

void printLexerOutput(const std::vector<Token> &tokens);

int doTokenization(ProgramState &programState);
