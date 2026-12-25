#include "funnel.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 using namespace funnel_lab;
 std::vector<std::string> steps={"view","signup","purchase"};
 Report r=analyze({{"a","view",1},{"a","signup",2},{"a","purchase",3},{"b","signup",1},{"b","view",2}},steps);
 assert(r.users==2&&r.steps[0].users==2&&r.steps[1].users==1&&r.steps[2].users==1);
 assert(r.steps[2].from_first==0.5&&r.steps[2].from_previous==1.0);
 Report empty=analyze({{"x","signup",1}},steps); assert(!empty.steps[1].has_from_first);
 bool bad=false; try{analyze({},{"view","view"});}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{analyze({{"","view",0}},{"view"});}catch(const std::invalid_argument&){bad=true;} assert(bad);
 Report tie=analyze({{"x","signup",10},{"x","view",10}},steps); assert(tie.steps[1].users==0);
}
