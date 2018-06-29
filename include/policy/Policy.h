#ifndef LIB_POLICY_H
#define LIB_POLICY_H


#include <costFunction/costFunction.h>
#include <c++/vector>

class Policy {
 private:
  std::vector<CostFunction> cost_functions_;
  std::vector<double> parameters_;

 public:
  double getNewVelocity();

};


#endif //LIB_POLICY_H
