#pragma once

#include "../src/helpers/Flags.h"
#include "../src/helpers/Logger.h"
#include "../src/parse/LambdaTerm.h"
#include "ProgramState.h"
#include "args.h"
#include "format.h"

/// Output params: `termPtr`
int doParsing(ProgramState &programState);
