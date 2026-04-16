#ifndef VM_H
#define VM_H

#include "Bytecode.h"
#include <vector>
#include <string>

class VM {
public:
    static bool execute(const std::vector<Instruction>& code, int depth = 0);
private:
    static const int MAX_DEPTH = 1000;
};

#endif
