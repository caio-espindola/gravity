#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include <string>
#include <cstring>
#include <fstream>
#include <omp.h>

#include "Planet.h"
#include "Body.h"
#include "Point.h"
#include "Tools.h"
#include "Data.h"
#include "Simulation.h"

using namespace std;

Simulation sim;
string prompt();
void quickTest();

int main(){
    Tools::clearScreen();

    sim.setupLog();

    while(true){
        cout << prompt() << "\n\n";
    }
}

void quickTest(){

    /*
sun 0 0 0 0 1.989E+27 695700
mercury -69816900 0 0 -2331.6 3.301E+20 2439.7
venus 0 -109200000 2087.4 0 4.8673E+21 6051.8
earth 152.1E+6 0 0 1757.4 5.972E+21 6371
moon 152505500 0 0 1815.36 8.099E+19 1737.4
mars 0 249232432 -1318.2 0 6.418E+20 3389.5
jupiter -816200000 0 0 -746.4 1.89813E+24 71488
saturn 0 -1514500000 548.4 0 5.68319E+23 60268
uranus 3006224700 0 0 389.4 8.681E+22 25362
neptune 0 4540670000 -322.2 0 1.0241E+23 24622
    */
   
    Planet* p_sun = new Planet("sun", 0, 0, 0, 0, Data::SOLARMASS, 695700);
    Planet* p_earth = new Planet("earth", Data::APHELION, 0, 0, 1757.4, Data::EARTHMASS, 6371);
    Planet* p_moon = new Planet("moon", Data::APHELION + Data::APOGEE, 0, 0, 1757.4 + 57.96, Data::LUNARMASS, 1737.4);

    p_sun->addChild(p_earth);
    p_sun->addChild(p_moon);
    p_earth->addChild(p_sun);
    p_earth->addChild(p_moon);
    p_moon->addChild(p_sun);
    p_moon->addChild(p_earth);

    vector<Body*> allBodies = {p_sun, p_earth, p_moon};

    ofstream file("log.txt");

    double* coords = new double[2];
    double* trajectory = new double[2];

    const int n = allBodies.size();

    if (n > omp_get_max_threads()){

        cout << "Object number greater than max threads" << "\n";

    }

#   pragma omp parallel num_threads(n)
{
        Body* obj = allBodies[omp_get_thread_num()];

        for (int i = 0; i < 525680; i++){ //525680

            if (omp_get_thread_num() == 0){
                p_sun->getCoords(coords);
                p_sun->getTrajectory(trajectory);

                file << Tools::coordsToString(coords);
            }

    #       pragma omp barrier
            obj->receiveGravity(allBodies);
    #       pragma omp barrier
            obj->updatePosition();
    #       pragma omp barrier

        }
}

    delete coords, p_sun, p_moon, p_earth;
    file.close(); 
}

string prompt(){

    cout << ">";
    string cmdfull;
    getline(cin, cmdfull);
    cout << "\n";

    string result = "Unknown command";

    string cmd[] = {"", "", ""};

    try {
        Tools::split(cmdfull, cmd, 3);
    } catch (invalid_argument e){
        return result;
    }

    if (cmd[0] == "time"){
        
        result = sim.time(cmd[1], cmd[2]);

    } else if (cmd[0] == "make"){

        result = sim.make(cmd[1]);

    } else if (cmd[0] == "delete"){

        result = sim.deleteObject(cmd[1]);

    } else if (cmd[0] == "edit"){

        result = sim.edit(cmd[1], cmd[2]);

    } else if (cmd[0] == "get"){

        result = sim.getData(cmd[1], cmd[2]);

    } else if (cmd[0] == "log"){

        result = sim.configLog(cmd[1], cmd[2]);

    } else if (cmd[0] == "quit" || cmd[0] == "q"){

        sim.closeLog();
        exit(0);

    } else if (cmd[0] == "quick"){

        quickTest();

    }

    return result;
}