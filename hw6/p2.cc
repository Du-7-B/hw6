#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor : public ExprNodeVisitor {
  bool num(ExprType tt) {
    return tt == ExprType::Integer || tt == ExprType::Float;
  }

  ExprType mix(ExprType aa, ExprType bb) {
    if (aa == ExprType::ErrorType || bb == ExprType::ErrorType)
      return ExprType::ErrorType;
    if (aa == bb)
      return aa;
    if (num(aa) && num(bb))
      return ExprType::Float;
    return ExprType::ErrorType;
  }

public:
  void visit(Variable &) override {}
  void visit(IntegerConstant &) override {}
  void visit(FloatConstant &) override {}
  void visit(BooleanConstant &) override {}

  void visit(UnaryArithOp &op) override {
    op.getOperand().accept(*this);
    auto tt = op.getOperand().getType();
    op.setType(num(tt) ? tt : ExprType::ErrorType);
  }

  void visit(LogicalNotOp &op) override {
    op.getOperand().accept(*this);
    auto tt = op.getOperand().getType();
    op.setType(tt == ExprType::Boolean ? tt : ExprType::ErrorType);
  }

  void visit(BinaryArithOp &op) override {
    op.getLHS().accept(*this);
    op.getRHS().accept(*this);
    auto aa = op.getLHS().getType();
    auto bb = op.getRHS().getType();
    op.setType(num(aa) && num(bb) ? mix(aa, bb) : ExprType::ErrorType);
  }

  void visit(EqualityOp &op) override {
    op.getLHS().accept(*this);
    op.getRHS().accept(*this);
    auto tt = mix(op.getLHS().getType(), op.getRHS().getType());
    op.setType(tt == ExprType::ErrorType ? tt : ExprType::Boolean);
  }

  void visit(RelationalOp &op) override {
    op.getLHS().accept(*this);
    op.getRHS().accept(*this);
    auto aa = op.getLHS().getType();
    auto bb = op.getRHS().getType();
    op.setType(num(aa) && num(bb) ? ExprType::Boolean : ExprType::ErrorType);
  }

  void visit(BinaryLogicalOp &op) override {
    op.getLHS().accept(*this);
    op.getRHS().accept(*this);
    auto aa = op.getLHS().getType();
    auto bb = op.getRHS().getType();
    op.setType(aa == ExprType::Boolean && bb == ExprType::Boolean
                   ? ExprType::Boolean : ExprType::ErrorType);
  }

  void visit(ConditionalOp &op) override {
    op.getCondition().accept(*this);
    op.getExprTrue().accept(*this);
    op.getExprFalse().accept(*this);
    auto tt = mix(op.getExprTrue().getType(), op.getExprFalse().getType());
    op.setType(op.getCondition().getType() == ExprType::Boolean
                   ? tt : ExprType::ErrorType);
  }
};

/// @brief Performs type checking on the expression @c expr, including all of
/// its subexpressions.
/// @param expr The expression, which is the root of the AST.
void typeCheck(Expr &expr) {
  TypeCheckVisitor vis;
  expr.accept(vis);
}

#endif // EXPR_TYPE_CHECK_HPP
