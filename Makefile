# Magic variables:
# 	$@ - Target name
# 	$< - Filename of first prereq
# 	$^ - All prerequisites separated by spaces, with duplicates removed
# 	$? - All prerequisites newer than the target, separated by spaces
# 	$+ - All prerequisites separated by spaces, keeping duplicates in order
# 	$* - The stem matched by % in a pattern rule
# 	$% - The target member name when the target is an archive (e.g., lib.a(foo.o))

CXX = clang++
CXXFLAGS = -glldb -O0 --std=c++20

BUILD_DIR = build

SRCS = src/main.cpp \
			 src/parse/LambdaTerm.cpp \
			 src/parse/LambdaVariable.cpp \
			 src/parse/LambdaAbstraction.cpp \
			 src/parse/LambdaApplication.cpp \
			 src/parse/LambdaTerm.FromTokens.cpp \
			 src/lex/Lexer.cpp \
			 src/lex/Token.cpp \
			 src/helpers/Flags.cpp

OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: main

main: $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# A little misleading since we are only making one OBJ
build/%.o: src/%.cpp
	@mkdir -p $$(dirname $@); # Since we may end up nesting directories in `build`
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -r build
	rm main


.PHONY: all clean

