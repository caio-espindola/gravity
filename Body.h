#pragma once

#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include "Point.h"
#include "Tools.h"
#include "Data.h"

class Body: public Point {
    public:

        Body(string name, double x, double y, double trajectory_abs_x, double trajectory_abs_y, double mass, double radius): Point(name, x, y, trajectory_abs_x, trajectory_abs_y){

            this->mass = abs(mass);
            this->radius = abs(radius);

        }

        virtual string getType() override {
            return "body";
        }

        bool colision(Body* b){
            double distance = this->getDistance(b);
            distance -= this->getRadius();
            distance -= b->getRadius();

            if (distance < 0){
                return true;
            } else {
                return false;
            }
        }

        void applyGravTo(Body* b){

            if (this == b){
                return;
            }
            
            Vector body_coords = b->getCoords();
            Vector this_coords = this->getCoords();

            Vector rel_vector = this_coords - body_coords;

            double acceleration = Tools::calcAcceleration(this->getMass(), rel_vector.modulus());
            double argument = rel_vector.argument();

            Vector polars(acceleration, argument, true);
            Vector cartesians = polars.toCartesian();

            b->applyTrajectory(cartesians);

        }

        void applyGravity(vector<Body*> bodies){

            for (Body* b : bodies){
                this->applyGravTo(b);
            }
            
        }

        void receiveGravity(vector<Body*> bodies){

            for (Body* b : bodies){
                b->applyGravTo(this);
            }

        }

        double getRadius(){
            return this->radius;
        }

        void setRadius(double radius){
            this->radius = abs(radius);
        }

        double getMass(){
            return this->mass;
        }

        void setMass(double mass){
            this->mass = abs(mass);
        }

        void inverse(){
            this->mass = (this->mass) * (-1);

            Vector inv = Vector() - this->getTrajectory();

            this->setTrajectory(inv);

        }

    private:

        double mass; // Tons
        double radius; // Kilometers
};