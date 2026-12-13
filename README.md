This probably won't build on your machine :)

# Dependencies

- [nlohmann/json](https://github.com/nlohmann/json)

# TODO

- Add a .gitignore. We generate a lot of build artifacts.
- Separate error printing from trace logging. Error should show unconditionally, trace should remain opt-in.
- Convert the --show-*-trace flags into --show-traces <opts> where <opts> specifies which phases traces are printed for
- Handle internal error propagation and reporting. Internal errors meaning traps that we expect to be unreachable.
- Option to limit output (e.g. "only print this many tokens in lexer output")
- Overhaul the test runner
- Write an actual README
- Write real tests (meaning more examples with some level of validation, not a better testing framework/test runner)
- Get rid of the `nholmann/json` dependency. There is only room for one parser in this repo.
- Bite the bullet and use CMake
