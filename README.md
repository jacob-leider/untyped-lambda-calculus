This probably won't build on your machine :)

# Dependencies

- [nlohmann/json](https://github.com/nlohmann/json)

# TODO

- Pass a logger to the lexer during tokenization
- Overhaul the test runner
- Write an actual README
- Write real tests (meaning more examples with some level of validation, not a better testing framework/test runner)
- Get rid of the `nholmann/json` dependency. There is only room for one parser in this repo.
- Bite the bullet and use CMake
- There should be no "space" token. Applications should be `(`, `expr`, `expr`, `)`. This will allow us to ignore whitespace in the lexing phase.
