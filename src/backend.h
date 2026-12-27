#ifndef BACKEND_H
#define BACKEND_H
#pragma once

#include <stdio.h>

#include "ir.h"
#include "tokeniser.h"

#define BFCC_DEFAULT_BUFFERSIZE (32 * 1024)
#define BFCC_C99_OUTPUT stdout

/*
    A structure that holds various options for the C99 backend.
*/
typedef struct c99_options_t
{
  size_t buffer_size;
} c99_options;

/*
    Sets the default options for a C99 backend.
*/
extern void c99_options_default(c99_options *);

typedef struct backend_t
{
  enum
  {
    backend_c99 = 0,
  } type;
  union {
    c99_options c99;
  } options;
} backend;

typedef struct
{
  instruction *first;
  size_t count;
} instruction_span;

/*
    Initializes the output stream with whatever data is needed.

    Should return 0 on success.
*/
extern int backend_begin(backend *, FILE *);

/*
    Called after all the tokens have been emitted.

    Should return 0 on success.
*/
extern int backend_end(backend *, FILE *);

/*
    Emits the necessary opcodes for the given instructions.

    Should return 0 on success.
*/
extern int backend_emit(backend *, FILE *, instruction_span);

#endif
