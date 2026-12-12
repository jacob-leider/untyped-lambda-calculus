# Magic variables:
# 	$@ - Target name
# 	$< - Filename of first prereq
# 	$^ - All prerequisites separated by spaces, with duplicates removed
# 	$? - All prerequisites newer than the target, separated by spaces
# 	$+ - All prerequisites separated by spaces, keeping duplicates in order
# 	$* - The stem matched by % in a pattern rule
# 	$% - The target member name when the target is an archive (e.g., lib.a(foo.o))

CXX = clang++
CXXFLAGS = -glldb -O0 --std=c++20 -I/opt/homebrew/include

BUILD_DIR = build

MAIN_SRCS = src/main.cpp
TEST_SRCS = tests/main.cpp
CLI_SRCS = cli/format.cpp \
					 cli/args.cpp

SRCS = src/parse/Term.cpp \
			 src/parse/LambdaTerm.cpp \
			 src/parse/LambdaVariable.cpp \
			 src/parse/LambdaAbstraction.cpp \
			 src/parse/LambdaApplication.cpp \
			 src/lex/Lexer.cpp \
			 src/lex/Token.cpp \
			 src/helpers/Flags.cpp \
			 src/helpers/Logger.cpp \
			 src/reduce/de_bruijn_index_notation.cpp

MAIN_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(MAIN_SRCS))
TEST_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SRCS))
CLI_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CLI_SRCS))

OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: main test

main: $(OBJS) $(MAIN_OBJS) $(CLI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(OBJS) $(TEST_OBJS) $(CLI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: %.cpp
	@mkdir -p $$(dirname $@); # Since we may end up nesting directories in `build`
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	# -f suppresses output when the files/directories don't exist
	rm -rf build
	rm -rf test.dSYM # debug symbols
	rm -rf main.dSYM # debug symbols
	rm -f main
	rm -f test


.PHONY: all clean

