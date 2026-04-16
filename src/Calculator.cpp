#include "Calculator.h"
#include "VM.h"

using namespace std;

Calculator* Calculator::instance = NULL;

Calculator::Calculator(){

}

Calculator::~Calculator(){}

Calculator* Calculator::getInstance(){
  if(instance == NULL)
    instance = new Calculator();

  return instance;
}

void Calculator::assignVariable(const string& idname, const vector<Instruction>& code) {
  idvalues[idname] = code;
}

bool Calculator::evaluateVariable(const string& idname, int depth) {
  if (idvalues.find(idname) == idvalues.end()) {
    return false; // Default for undefined variables
  }
  return VM::execute(idvalues[idname], depth);
}
