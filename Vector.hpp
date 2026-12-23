#pragma once

#include <iostream>
#include <cmath>
#include <cstdint>
#include "Tools.h"
#include "Data.h"

class Vector {

    public:

    bool is_polar;
    double x, y;

    Vector(double x, double y){
        this->x = x;
        this->y = y;
        is_polar = false;
    }

    Vector(double x, double y, bool polar) : Vector(x, y){
        is_polar = polar;
    }

    Vector() : Vector(0, 0){}

    void intoArray(double* target){
        target[0] = this->x;
        target[1] = this->y;
    }

    double modulus(){

        if (is_polar) {return x;}

        return sqrt((x*x) + (y*y));
    }

    Vector toPolar(){

        if (is_polar) {return *this;}

        double rho = this->modulus();
        double theta = this->argument();

        return Vector(rho, theta, true);
    }

    Vector toCartesian(){
        
        if (! is_polar) {return *this;}

        double nx = cos(y) * x;
        double ny = sin(y) * x;

        return Vector(nx, ny, false);
    }

    string toString(){
        string line = to_string(x) + ";" + to_string(y);
        return line;
    }

    double argument(){

        if (is_polar) {return y;}

        if (x == 0 && y > 0){ // 90 deg

            return Data::PI / 2;

        } else if (x == 0 && y < 0){ // 270 deg

            return 3 * Data::PI / 2;

        } else if (x < 0){ // 2nd and 3rd quadrants

            return atan(y/x) + Data::PI;

        } else if (x > 0 && y <= 0){ // 4th quadrant and 360 deg

            return atan(y/x) + (2 * Data::PI);

        } else if (x == 0 && y == 0){ // (0, 0)

            return 0;
            
        }

        return atan(y/x); // 1st quadrant
    }

    Vector operator + (const Vector &n){
        return Vector(this->x + n.x, this->y + n.y);
    }

    Vector operator - (const Vector &n){
        return Vector(this->x - n.x, this->y - n.y);
    }

    private:


};