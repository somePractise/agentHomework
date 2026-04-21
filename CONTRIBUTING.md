# Contributing

Thank you for contributing. This file contains minimal guidance to get started.

Quick start
- Ensure you have Python 3, CMake 3.15+, and a C compiler installed.
- Regenerate configuration if you modify `config/modules`:

```bash
python3 tools/generate_config.py --input-dir config/modules --output generated
```

- Create a feature branch, make changes, run unit tests locally:

```bash
mkdir build && cd build
cmake .. -DDISABLE_TARGET_MCAL=ON
cmake --build .
ctest --output-on-failure
```

CI
- Push branches to trigger GitHub Actions which runs configure, build, tests, generated-config validation, and cppcheck.

Code style
- Follow existing project C style. Add tests for new behavior and update docs.

License
- By contributing you agree your contributions will be made under the project license (see `LICENSE`).
