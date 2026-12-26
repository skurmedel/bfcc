/*
    Copyright (c) 2013, Simon Otter
    All rights reserved.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are met:
        * Redistributions of source code must retain the above copyright
          notice, this list of conditions and the following disclaimer.
        * Redistributions in binary form must reproduce the above copyright
          notice, this list of conditions and the following disclaimer in the
          documentation and/or other materials provided with the distribution.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
    ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
    WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
    DISCLAIMED. IN NO EVENT SHALL SIMON OTTER BE LIABLE FOR ANY
    DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
    (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
    LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
    ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
    (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
    SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef IR_H
#define IR_H
#include <cstdint>
#pragma once

#include <stdint.h>
#ifndef UINT8_MAX
// This could be relaxed but esoteric platforms are not my wheelhouse.
#error A C compiler with uint8_t support is required.
#endif

typedef enum
{
  op_incr_ptr = 0,
  op_decr_ptr = 1,
  op_incr = 2,
  op_decr = 3,
  op_output = 4,
  op_input = 5,
  op_jump_fwd = 6,
  op_jump_back = 7,
} ir_opcode;

typedef struct
{
  uint8_t op : 4;
  /*
    The argument is to be interpreted as a count - 1 for all operations except IO.

    The argument is to be ignored for IO instructions.
  */
  uint8_t arg : 4;
} instruction;

#endif
