#pragma once

#include <string>

#include "../src/helpers/Logger.h"
#include "../src/parse/LambdaTerm.h"
#include "ProgramState.h"
#include "args.h"
#include "format.h"

/// Out params: `dbiTermPtr`
int doReduction(ProgramState &programState);
