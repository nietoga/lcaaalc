#ifndef BYTECODE_H
#define BYTECODE_H

#include <string>
#include <vector>

enum OpCode {
    OP_PUSH_TRUE,
    OP_PUSH_FALSE,
    OP_LOAD_VAR,
    OP_AND,
    OP_OR,
    OP_NOT,
    OP_IMPL,
    OP_EQUIV
};

struct Instruction {
    OpCode opcode;
    std::string varName;

    Instruction(OpCode op) : opcode(op), varName("") {}
    Instruction(OpCode op, const std::string& name) : opcode(op), varName(name) {}
};

#endif
