#ifndef EXPR_HPP
#define EXPR_HPP

#include <memory>
#include <string>
#include <utility>

class ExprNode {
public:
  ExprNode() = default;

  virtual double evaluate(double x) const = 0;

  virtual double derivative(double x) const = 0;

  virtual std::string toString() const = 0;
  
  virtual ~ExprNode() = default;
};

class Expr {
  std::shared_ptr<ExprNode> mNode;

  Expr(std::shared_ptr<ExprNode> ptr) : mNode{std::move(ptr)} {}

public:
  Expr(double value);

  double evaluate(double xx) const { return mNode->evaluate(xx); }
  double derivative(double xx) const { return mNode->derivative(xx); }
  std::string toString() const { return mNode->toString(); }

  static const Expr x;

  friend Expr operator+(const Expr &aa);
  friend Expr operator-(const Expr &aa);
  friend Expr operator+(const Expr &aa, const Expr &bb);
  friend Expr operator-(const Expr &aa, const Expr &bb);
  friend Expr operator*(const Expr &aa, const Expr &bb);
  friend Expr operator/(const Expr &aa, const Expr &bb);
};

class Variable : public ExprNode {
public:
  double evaluate(double xx) const override { return xx; }
  double derivative(double) const override { return 1; }
  std::string toString() const override { return "x"; }
};

const Expr Expr::x{std::make_shared<Variable>()};

class Constant : public ExprNode {
  double mValue;

public:
  explicit Constant(double value) : mValue{value} {}

  double evaluate(double) const override { return mValue; }
  double derivative(double) const override { return 0; }
  std::string toString() const override { return std::to_string(mValue); }
};

Expr::Expr(double value) : mNode{std::make_shared<Constant>(value)} {}

enum class UnaryOpKind {
  UOK_Plus, UOK_Minus
};

class UnaryOperator : public ExprNode {
  UnaryOpKind mOpKind;
  Expr mOperand;

public:
  UnaryOperator(UnaryOpKind op, Expr operand) : mOpKind{op}, mOperand{std::move(operand)} {}

  double evaluate(double xx) const override {
    if (mOpKind == UnaryOpKind::UOK_Plus)
      return mOperand.evaluate(xx);
    return -mOperand.evaluate(xx);
  }
  double derivative(double xx) const override {
    if (mOpKind == UnaryOpKind::UOK_Plus)
      return mOperand.derivative(xx);
    return -mOperand.derivative(xx);
  }
  std::string toString() const override {
    if (mOpKind == UnaryOpKind::UOK_Plus)
      return "+(" + mOperand.toString() + ")";
    return "-(" + mOperand.toString() + ")";
  }
};

class BinaryOperator : public ExprNode {
protected:
  Expr mLeft;
  Expr mRight;

public:
  BinaryOperator(Expr left, Expr right)
      : mLeft{std::move(left)}, mRight{std::move(right)} {}
};

class PlusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double xx) const override {
    return mLeft.evaluate(xx) + mRight.evaluate(xx);
  }
  double derivative(double xx) const override {
    return mLeft.derivative(xx) + mRight.derivative(xx);
  }
  std::string toString() const override {
    return "(" + mLeft.toString() + ") + (" + mRight.toString() + ")";
  }
};

class MinusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double xx) const override {
    return mLeft.evaluate(xx) - mRight.evaluate(xx);
  }
  double derivative(double xx) const override {
    return mLeft.derivative(xx) - mRight.derivative(xx);
  }
  std::string toString() const override {
    return "(" + mLeft.toString() + ") - (" + mRight.toString() + ")";
  }
};

class MultiplyOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double xx) const override {
    return mLeft.evaluate(xx) * mRight.evaluate(xx);
  }
  double derivative(double xx) const override {
    return mLeft.derivative(xx) * mRight.evaluate(xx) +
           mLeft.evaluate(xx) * mRight.derivative(xx);
  }
  std::string toString() const override {
    return "(" + mLeft.toString() + ") * (" + mRight.toString() + ")";
  }
};

class DivideOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double xx) const override {
    return mLeft.evaluate(xx) / mRight.evaluate(xx);
  }
  double derivative(double xx) const override {
    return (mLeft.derivative(xx) * mRight.evaluate(xx) -
            mLeft.evaluate(xx) * mRight.derivative(xx)) /
           (mRight.evaluate(xx) * mRight.evaluate(xx));
  }
  std::string toString() const override {
    return "(" + mLeft.toString() + ") / (" + mRight.toString() + ")";
  }
};

Expr operator+(const Expr &aa) {
  return {std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Plus, aa)};
}

Expr operator-(const Expr &aa) {
  return {std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Minus, aa)};
}

Expr operator+(const Expr &aa, const Expr &bb) {
  return {std::make_shared<PlusOp>(aa, bb)};
}

Expr operator-(const Expr &aa, const Expr &bb) {
  return {std::make_shared<MinusOp>(aa, bb)};
}

Expr operator*(const Expr &aa, const Expr &bb) {
  return {std::make_shared<MultiplyOp>(aa, bb)};
}

Expr operator/(const Expr &aa, const Expr &bb) {
  return {std::make_shared<DivideOp>(aa, bb)};
}

#endif // EXPR_HPP
