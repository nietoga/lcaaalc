#include "VM.h"
#include "Calculator.h"
#include "Exceptions.h"
#include <stack>
#include <iostream>

using namespace std;

bool VM::execute(const vector<Instruction>& code, int depth) {
    if (depth > MAX_DEPTH) {
        cerr << "Error: Maximum recursion depth exceeded" << endl;
        throw Exception(); // Using generic Exception from Exceptions.h
    }

    stack<bool> s;
    Calculator* calc = Calculator::getInstance();

    for (const auto& inst : code) {
        switch (inst.opcode) {
            case OP_PUSH_TRUE:
                s.push(true);
                break;
            case OP_PUSH_FALSE:
                s.push(false);
                break;
            case OP_LOAD_VAR:
                s.push(calc->evaluateVariable(inst.varName, depth + 1));
                break;
            case OP_AND: {
                bool b = s.top(); s.pop();
                bool a = s.top(); s.pop();
                s.push(a && b);
                break;
            }
            case OP_OR: {
                bool b = s.top(); s.pop();
                bool a = s.top(); s.pop();
                s.push(a || b);
                break;
            }
            case OP_NOT: {
                bool a = s.top(); s.pop();
                s.push(!a);
                break;
            }
            case OP_IMPL: {
                bool b = s.top(); s.pop();
                bool a = s.top(); s.pop();
                s.push(!a || b);
                break;
            }
            case OP_EQUIV: {
                bool b = s.top(); s.pop();
                bool a = s.top(); s.pop();
                s.push(a == b);
                break;
            }
        }
    }

    if (s.empty()) return false;
    return s.top();
}
