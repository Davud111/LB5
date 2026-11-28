#include <SFML/Graphics.hpp>
#include <optional>
#include <sstream>
#include <iomanip>
#include <iostream>
#include "physics.hpp"
void handleInput(sf::RenderWindow& w,Car& c,bool& paused){
    using K=sf::Keyboard::Key;
    while(const auto event=w.pollEvent()){
        if(event->is<sf::Event::Closed>()) w.close();
        if(const auto* k=event->getIf<sf::Event::KeyPressed>()){
            if(k->code==K::Escape) w.close();
            if(k->code==K::R){c.reset();paused=false;}
            if(k->code==K::Space && c.phase==Car::Ready){c.phase=Car::Accelerating;paused=false;}
            if(k->code==K::P && (c.phase==Car::Accelerating||c.phase==Car::Braking)) paused=!paused;
            if(c.phase==Car::Ready){
                if(k->code==K::Up) c.traction=std::min(8000.0,c.traction+1000);
                if(k->code==K::Down) c.traction=std::max(1000.0,c.traction-1000);
                if(k->code==K::Right) c.brake=std::min(8000.0,c.brake+1000);
                if(k->code==K::Left) c.brake=std::max(1000.0,c.brake-1000);
            }
        }
    }
}
void drawScene(sf::RenderWindow& w,const sf::Font& font,const Car& c,bool paused){
    w.clear(sf::Color(23,30,44));
    auto rect=[&](float x,float y,float width,float height,sf::Color color){sf::RectangleShape s({width,height});s.setPosition({x,y});s.setFillColor(color);w.draw(s);};
    auto text=[&](const std::string& str,float x,float y,unsigned size,sf::Color color=sf::Color::White){sf::Text t(font,str,size);t.setPosition({x,y});t.setFillColor(color);w.draw(t);};
    const char* names[]={"READY","ACCELERATING","BRAKING","FINISHED"};
    text("CAR MOTION | LAB 5 / VARIANT 1",24,18,25,sf::Color(100,215,240));
    std::ostringstream info; info<<std::fixed<<std::setprecision(2)<<"Status: "<<(paused?"PAUSED":names[c.phase])<<"\nMass: "<<c.mass<<" kg     Target: "<<c.target<<" m/s (72 km/h)\nTraction: "<<c.traction<<" N     Brake: "<<c.brake<<" N\nSpeed: "<<c.v<<" m/s ("<<c.v*3.6<<" km/h)\nPosition / distance: "<<c.x<<" m     Time: "<<c.t<<" s\nAcceleration time: "<<c.accelTime<<" s\nBraking distance: "<<c.brakeDistance<<" m";
    text(info.str(),24,62,21);
    text("UP/DOWN: traction  |  LEFT/RIGHT: brake (READY only)",24,305,18);
    text("SPACE: start  |  P: pause/resume  |  R: reset  |  ESC: exit",24,335,18);
    rect(0,395,1000,145,sf::Color(63,70,79));
    double scale=3.6; float cx=static_cast<float>(45+c.x*scale); // max distance 400 m: camera follows
    float offset=std::max(0.f,cx-820.f); cx-=offset;
    for(int i=0;i<60;++i){float px=45.f+i*36.f-offset;if(px>=0 && px<1000){rect(px,510,2,14,sf::Color(185,192,200));if(i%5==0)text(std::to_string(i*10)+" m",px,545,14);}}
    rect(cx,440,100,45,sf::Color(45,180,220));rect(cx+25,415,52,30,sf::Color(45,180,220));rect(cx+32,420,38,20,sf::Color(170,225,245));
    for(float dx:{13.f,68.f}){sf::CircleShape wheel(15);wheel.setPosition({cx+dx,475});wheel.setFillColor(sf::Color(15,17,24));wheel.setOutlineThickness(2);wheel.setOutlineColor(sf::Color(175,185,195));w.draw(wheel);}
    w.display();
}
int main(){
    sf::RenderWindow window(sf::VideoMode({1000,600}),"Car Motion - SFML Lab 5");window.setFramerateLimit(60);window.setKeyRepeatEnabled(false);
    sf::Font font;
    if(!font.openFromFile("C:/Windows/Fonts/arial.ttf")){std::cerr<<"Cannot load Windows Arial font\n";return 1;}
    Car car;bool paused=false;sf::Clock clock;double accumulator=0;constexpr double dt=1.0/120;
    while(window.isOpen()){
        double elapsed=std::min(0.1,static_cast<double>(clock.restart().asSeconds()));
        handleInput(window,car,paused);if(!window.isOpen())break;
        if(!paused && (car.phase==Car::Accelerating||car.phase==Car::Braking)){accumulator+=elapsed;while(accumulator>=dt){car.step(dt);accumulator-=dt;}}else accumulator=0;
        drawScene(window,font,car,paused);
    }
}
