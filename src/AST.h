#pragma once
#include <string>
#include <vector>
#include "Bytecode.h"

class AST {
 public:
  AST();
  virtual ~AST();
  virtual bool evaluate() = 0;
  virtual void compile(std::vector<Instruction>& code) = 0;
};

class BinaryNode : public AST {
 public:
  BinaryNode(AST* left, AST* right);
  ~BinaryNode();
  AST* getLeftSubTree() const;
  AST* getRightSubTree() const;
 private:
  AST* leftTree;
  AST* rightTree;
};

class UnaryNode : public AST {
 public:
  UnaryNode(AST* sub);
  ~UnaryNode();
  AST* getSubTree() const;
 private:
  AST* subTree;
};

class OrNode : public BinaryNode {
 public:
  OrNode(AST* left, AST* right);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class AndNode : public BinaryNode {
 public:
  AndNode(AST* left, AST* right);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class ImplNode : public BinaryNode {
 public:
  ImplNode(AST* left, AST* right);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class EquivNode : public BinaryNode {
 public:
  EquivNode(AST* left, AST* right);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class NegNode : public UnaryNode {
 public:
  NegNode(AST* sub);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class AssignNode : public UnaryNode {
 public:
  AssignNode(const std::string& idname, AST* sub);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
 private:
  std::string idname;
};

class StatementNode : public AST {
 public:
  StatementNode(bool val);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
 private:
  bool val;
};

class QueryNode : public UnaryNode {
 public:
  QueryNode(AST* sub);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
};

class IdNode : public AST {
 public:
  IdNode(const std::string& idname);
  bool evaluate();
  void compile(std::vector<Instruction>& code);
 private:
  std::string idname;
};
