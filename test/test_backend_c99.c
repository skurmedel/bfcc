#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "unity.h"

#include "backend.h"

#define OUTPUT_BUF_SIZE 4096
static char output_buf[OUTPUT_BUF_SIZE] = {0};
static FILE *output = NULL;
static c99_options options;

void setUp()
{
  memset(output_buf, 0, OUTPUT_BUF_SIZE);
#if defined(__APPLE__) || _POSIX_C_SOURCE >= 200809L
  output = fmemopen(output_buf, OUTPUT_BUF_SIZE - 1, "w");
#else
#error This platform is not tested at the moment.
#endif
  c99_options_default(&options);
}

void tearDown()
{
  fclose(output);
}

void emit_tester(instruction input, char const *expected)
{
  backend b = {.type = backend_c99, .options.c99 = options};
  instruction_span span = {.first = &input, .count = 1};
  TEST_ASSERT_EQUAL_INT(0, backend_emit(&b, output, span));
  TEST_ASSERT_EQUAL_STRING(output_buf, expected);
}

#define TEST_EMIT(name, instruction, expected)                                                                         \
  void test_emit_##name(void)                                                                                          \
  {                                                                                                                    \
    emit_tester(instruction, expected);                                                                                \
  }

#define INSTRUCTION(name) (instruction){.op = name, .arg = 0}

TEST_EMIT(op_incr_ptr, INSTRUCTION(op_incr_ptr), "\tp++;")
TEST_EMIT(op_decr_ptr, INSTRUCTION(op_decr_ptr), "\tp--;")

int main(int argc, char *argv[])
{
  UNITY_BEGIN();
  RUN_TEST(test_emit_op_incr_ptr);
  RUN_TEST(test_emit_op_decr_ptr);
  return UNITY_END();
}
