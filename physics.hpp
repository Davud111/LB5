#pragma once
#include <algorithm>
#include <cmath>
struct Car {
    double mass=1000, traction=2000, brake=4000, target=20;
    double x=0,v=0,t=0,accelTime=0,brakeStart=0,brakeDistance=0;
    enum Phase {Ready, Accelerating, Braking, Finished} phase=Ready;
    void reset(){ x=v=t=accelTime=brakeStart=brakeDistance=0; phase=Ready; }
    void step(double dt){
        while(dt>1e-10 && (phase==Accelerating || phase==Braking)){
            if(phase==Accelerating){
                double a=traction/mass, h=std::min(dt,std::max(0.0,(target-v)/a));
                x+=v*h+a*h*h/2; v+=a*h; t+=h; dt-=h;
                if(v>=target-1e-9){ v=target; accelTime=t; brakeStart=x; phase=Braking; }
            } else {
                double a=brake/mass, h=std::min(dt,v/a);
                x+=v*h-a*h*h/2; v-=a*h; t+=h; dt-=h; brakeDistance=x-brakeStart;
                if(v<=1e-9){v=0; phase=Finished;}
            }
        }
    }
};
