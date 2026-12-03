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

SRCS = src/parse/LambdaTerm.cpp \
			 src/parse/LambdaVariable.cpp \
			 src/parse/LambdaAbstraction.cpp \
			 src/parse/LambdaApplication.cpp \
			 src/parse/LambdaTerm.FromTokens.cpp \
			 src/lex/Lexer.cpp \
			 src/lex/Token.cpp \
			 src/helpers/Flags.cpp

MAIN_OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/main_objs/%.o,$(MAIN_SRCS))
TEST_OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/test_objs/%.o,$(TEST_SRCS))
OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/shared_objs/%.o,$(SRCS))

all: main test

main: $(OBJS) $(MAIN_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/shared_objs/%.o: src/%.cpp
	@mkdir -p $$(dirname $@); # Since we may end up nesting directories in `build`
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/main_objs/%.o: src/%.cpp
	@mkdir -p $$(dirname $@); # Since we may end up nesting directories in `build`
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/test_objs/%.o: src/%.cpp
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

