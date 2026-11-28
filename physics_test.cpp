#include "physics.hpp"
#include <iostream>
#include <iomanip>
int main(){
 std::cout<<std::fixed<<std::setprecision(2)<<"Traction N | Brake N | Accel s | Brake m\n";
 bool ok=true;
 for(auto p:{std::pair<double,double>{1000,4000},{2000,4000},{4000,4000},{2000,2000},{2000,8000}}){
 Car c;c.traction=p.first;c.brake=p.second;c.phase=Car::Accelerating;
 for(int i=0;i<100000 && c.phase!=Car::Finished;++i)c.step(1.0/120);
 std::cout<<c.traction<<" | "<<c.brake<<" | "<<c.accelTime<<" | "<<c.brakeDistance<<'\n';
 ok &= c.phase==Car::Finished && std::abs(c.accelTime-c.mass*c.target/c.traction)<1e-7 && std::abs(c.brakeDistance-c.mass*c.target*c.target/(2*c.brake))<1e-7;
 }
 std::cout<<(ok?"PASS":"FAIL")<<'\n';return ok?0:1;
}
