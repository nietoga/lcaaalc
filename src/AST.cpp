#include "AST.h"
#include "Calculator.h"
#include <iostream>
#include <ios>

using namespace std;

Calculator* calc = Calculator::getInstance();

AST::AST() {}

AST::~AST() {}

BinaryNode::BinaryNode(AST* left, AST* right):
  AST(),
  leftTree(left),
  rightTree(right)
{}

BinaryNode::~BinaryNode() {
  try {
    delete leftTree;
  } catch (...) {}

  try {
    delete rightTree;
  } catch(...) {}

  leftTree = rightTree = nullptr;
}
   
AST* BinaryNode::getLeftSubTree() const {
  return leftTree;
}

AST* BinaryNode::getRightSubTree() const {
  return rightTree;
}

UnaryNode::UnaryNode(AST* sub):
  AST(),
  subTree(sub)
{}

UnaryNode::~UnaryNode() {
  try {
    delete subTree;
  } catch (...) {}

  subTree = nullptr;
}
   
AST* UnaryNode::getSubTree() const {
  return subTree;
}

OrNode::OrNode(AST* left, AST* right):
  BinaryNode(left,right)
{}

bool OrNode::evaluate() {
  return getLeftSubTree()->evaluate() || getRightSubTree()->evaluate();
}

void OrNode::compile(vector<Instruction>& code) {
  getLeftSubTree()->compile(code);
  getRightSubTree()->compile(code);
  code.push_back(Instruction(OP_OR));
}

AndNode::AndNode(AST* left, AST* right):
  BinaryNode(left,right)
{}

bool AndNode::evaluate() {
  return getLeftSubTree()->evaluate() && getRightSubTree()->evaluate();
}

void AndNode::compile(vector<Instruction>& code) {
  getLeftSubTree()->compile(code);
  getRightSubTree()->compile(code);
  code.push_back(Instruction(OP_AND));
}

StatementNode::StatementNode(bool val) :
  AST(),
  val(val)
{}

bool StatementNode::evaluate() {
  return val;
}

void StatementNode::compile(vector<Instruction>& code) {
  if (val) code.push_back(Instruction(OP_PUSH_TRUE));
  else code.push_back(Instruction(OP_PUSH_FALSE));
}

ImplNode::ImplNode(AST* left, AST* right):
  BinaryNode(left, right){}

bool ImplNode::evaluate(){
  return ! getLeftSubTree()->evaluate() || getRightSubTree()->evaluate();
}

void ImplNode::compile(vector<Instruction>& code) {
  getLeftSubTree()->compile(code);
  getRightSubTree()->compile(code);
  code.push_back(Instruction(OP_IMPL));
}

EquivNode::EquivNode(AST* left, AST* right):
  BinaryNode(left, right){}

bool EquivNode::evaluate(){
  bool left = getLeftSubTree()->evaluate();
  bool right = getRightSubTree()->evaluate();
  return (!left && !right) || (left && right);
}

void EquivNode::compile(vector<Instruction>& code) {
  getLeftSubTree()->compile(code);
  getRightSubTree()->compile(code);
  code.push_back(Instruction(OP_EQUIV));
}

NegNode::NegNode(AST* sub)
  :UnaryNode(sub)
{}

bool NegNode::evaluate(){
  return ! getSubTree()->evaluate();
}

void NegNode::compile(vector<Instruction>& code) {
  getSubTree()->compile(code);
  code.push_back(Instruction(OP_NOT));
}

AssignNode::AssignNode(const string& idname, AST* sub)
  :UnaryNode(sub),idname(idname)
{}

bool AssignNode::evaluate(){
  vector<Instruction> code;
  compile(code);
  // The compile for AssignNode will already handle storage.
  // But wait, the current evaluate just runs it.
  // For the improvement, we want to compile and store.

  vector<Instruction> subCode;
  getSubTree()->compile(subCode);
  calc->assignVariable(idname, subCode);

  return calc->evaluateVariable(idname);
}

void AssignNode::compile(vector<Instruction>& code) {
  // Normally compile doesn't assign, but we need it for AST structure
  getSubTree()->compile(code);
}

QueryNode::QueryNode(AST* sub):
  UnaryNode(sub)
{}

#include "VM.h"

bool QueryNode::evaluate(){
  vector<Instruction> code;
  getSubTree()->compile(code);

  bool value = VM::execute(code);
  cout << boolalpha << value << noboolalpha << endl;

  return value;
}

void QueryNode::compile(vector<Instruction>& code) {
  getSubTree()->compile(code);
}

IdNode::IdNode(const string& idname)
  :idname(idname)
{}

bool IdNode::evaluate(){
  return calc->evaluateVariable(idname);
}

void IdNode::compile(vector<Instruction>& code) {
  code.push_back(Instruction(OP_LOAD_VAR, idname));
}
