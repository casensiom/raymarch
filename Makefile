CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -O0 -g
COV_FLAGS = -fprofile-instr-generate -fcoverage-mapping -O0
TEST_BIN = test_all

.PHONY: run test coverage clean

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): test_all.c vector.h matrix.h
	$(CC) $(CFLAGS) -o $@ test_all.c -lm

coverage: clean
	$(CC) $(CFLAGS) $(COV_FLAGS) -o $(TEST_BIN) test_all.c -lm
	LLVM_PROFILE_FILE="$(TEST_BIN).profraw" ./$(TEST_BIN)
	xcrun llvm-profdata merge -sparse $(TEST_BIN).profraw -o $(TEST_BIN).profdata
	xcrun llvm-cov report ./$(TEST_BIN) -instr-profile=$(TEST_BIN).profdata -ignore-filename-regex='test_all\.c'
	xcrun llvm-cov show ./$(TEST_BIN) -instr-profile=$(TEST_BIN).profdata -ignore-filename-regex='test_all\.c' -format=html -output-dir=coverage_html

run: clean
	$(CC) $(CFLAGS) -o render render.c -lm
	./render

clean:
	rm -f $(TEST_BIN) $(TEST_BIN).profraw $(TEST_BIN).profdata
	rm -rf coverage_html
	rm -rf output-*.ppm
	rm -rf render
