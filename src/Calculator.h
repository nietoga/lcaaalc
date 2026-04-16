#include <map>
#include <string>
#include <vector>
#include "Bytecode.h"

class Calculator {
 public:
  ~Calculator();
  static Calculator* getInstance();
  void assignVariable(const std::string& idname, const std::vector<Instruction>& code);
  bool evaluateVariable(const std::string& idname, int depth = 0);
 private:
  std::map<std::string, std::vector<Instruction>> idvalues;
  //Singleton
  static Calculator* instance;//Onliest instance
  Calculator();//Not allowing to instantiate
  Calculator(const Calculator& other);//Not allowing to copy
  Calculator& operator=(const Calculator& other);//Not allowing to assign
};
