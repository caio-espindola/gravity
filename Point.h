#pragma once

#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include "Tools.h"
#include "Vector.hpp"

class Point {
    public:
        
        Point(string name, double x, double y, double trajectory_abs_x, double trajectory_abs_y){
            coords = Vector(x, y);
            trajectory_abs = Vector(trajectory_abs_x, trajectory_abs_y);
            this->name = name;
        }

        bool equals(Point* p){

            return (this->getName() == p->getName());

        }

        string getName(){
            return this->name;
        }

        void setName(string name){
            this->name = name;
        }

        virtual string getType(){
            return "point";
        }

        void updatePosition(){ // Alters the point's position based on its current trajectory

            Vector v1 = this->getTrajectory();
            Vector v2 = this->getCoords();

            Vector new_coords = v1 + v2;

            this->setCoords(new_coords);

        }

        void applyTrajectory(Vector v2){ // Receives a vector and updates this point's absolute trajectory as the sum of the previous trajectory and the new parameter

            Vector v1 = this->getTrajectory();
            Vector sum = v1 + v2;

            this->setTrajectory(sum);

        }

        double getSpeed(){ // Returns the absolute speed of the point in kilometers per minute
            return trajectory_abs.modulus();
        }

        double getSpeed(Point* p){ // Receives a second point and returns this point's speed relative to it

            Vector v1 = this->getTrajectory();
            Vector v2 = p->getTrajectory();

            Vector rel = v1 - v2;
            return rel.modulus();
        }

        Vector getTrajectory(){ // Returns the current absolute trajectory

            return this->trajectory_abs;

        }
        
        Vector getCoords(){

            return this->coords;

        }

        void setCoords(double x, double y){
            this->coords.x = x;
            this->coords.y = y;
        }

        void setCoords(Vector coordinates){

            this->coords.x = coordinates.x;
            this->coords.y = coordinates.y;

        }

        void setTrajectory(double dx, double dy){

            this->trajectory_abs.x = dx;
            this->trajectory_abs.y = dy;

        }

        void setTrajectory(Vector traj){

            this->trajectory_abs.x = traj.x;
            this->trajectory_abs.y = traj.y;

        }

        double getDistance(Point* p){

            Vector v1 = this->getCoords();
            Vector v2 = p->getCoords();

            Vector rel = v1 - v2;

            return rel.modulus();

        }

    private:
        
        Vector coords;
        Vector trajectory_abs;
        string name;
};