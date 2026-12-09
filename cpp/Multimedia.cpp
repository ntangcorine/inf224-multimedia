#include <iostream>
#include <string>
using namespace std;
#include "Multimedia.h"
#include <cstring>
#include <fstream>
#include <sstream>

// Note: showMultimedia() and playMultimedia() are pure virtual methods
// and must be implemented in derived classes (Photo, Video, Film)
// This file is kept for potential future use, but implementations
// are now handled by each subclass.

//implementation of the writeToFile method  


void Multimedia::writeToFile(std::ofstream &os) const {
    if (!os) {
        cerr <<"Error opening the file for writing." << endl;
        return ;
    }
    os <<"Class: " << getClassType()<< std::endl;
    showMultimedia(os);
}

//implementation of the readFromFile method
void Multimedia::readFromFile(std::ifstream &is) {
    if (!is) {
        cerr <<"Error opening the file for reading." << endl;
        return ;
    }

    std::string line;

    // information about the name of the multimedia object
    std::getline(is, line);
    {
        std::stringstream ss(line);
        std::string key;
        std::getline(ss, key, ':');
        std::getline(ss, name);
        if (!name.empty() && name[0] == ' ')
            name.erase(0, 1);
    }

    //information about the filepath of the object
    std::getline(is, line);
    {
        std::stringstream ss(line);
        std::string key;
        std::getline(ss, key, ':');
        std::getline(ss, name_obj);
        if (!name_obj.empty() && name_obj[0] == ' ')
            name_obj.erase(0, 1);
    }
}

// Implementation of operator>>
std::istream &operator>>(std::istream &is, Multimedia &m) {
    std::ifstream* fileStream = dynamic_cast<std::ifstream*>(&is);
    if (fileStream) {
        m.readFromFile(*fileStream);
    }
    return is;
}
// Implementation of operator<<
std::ostream &operator<<(std::ostream &os, const Multimedia &m) {
    std::ofstream* fileStream = dynamic_cast<std::ofstream*>(&os);
    if (fileStream) {
        m.writeToFile(*fileStream);
    }
    return os;
}

