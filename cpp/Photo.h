/**
 * @file Photo.h
 * @brief Photo multimedia type with geolocation metadata.
 */

#ifndef PHOTO_H
#define PHOTO_H

#include <iostream>
#include <string>
#include "Multimedia.h"
#include <sstream>

/**
 * @class Photo
 * @brief Represents a photo with latitude/longitude metadata.
 *
 * Inherits from `Multimedia` and adds geolocation fields. Implements
 * serialization/deserialization helpers used by the Data storage.
 */
class Photo: public Multimedia{
    public:
        /**
         * @brief Destructor prints a debug message on deletion.
         */
        ~Photo(){std::cout << "\nJe suis la Photo " << getName() << " et je viens d'être supprimée" << std::endl; }

        /** @brief Get latitude. */
        double getLat() const { return latitude; }
        /** @brief Get longitude. */
        double getLong() const { return longitude; }

        /**
         * @brief Display photo metadata.
         * @param os Output stream to write into.
         */
        void showMultimedia (std::ostream& os) const override {
            os <<"Name: " << getName()<< "\n"
               << "Filename: " << getFilename() <<"\n"
               <<"Latitude: "<<getLat()<<"\n"
               <<"Longitude: "<<getLong()<<"\n";
        }

        /** @brief Open the photo with the configured viewer. */
        void playMultimedia() const override{
            std::string finalpath = "imagej " +getFilename() + "&";
            system(finalpath.c_str());
        };

        /** @brief Return class name for serialization. */
        std::string getClassType() const override {
            return "Photo";
        }

        /**
         * @brief Serialize fields (name, filename, latitude, longitude).
         */
        void writeToFile(std::ofstream &os) const override {
            if (!os) {
                std::cerr <<"Error opening the file for writing." << std::endl;
                return ;
            }
            os << "Name: " << getName() << "\n";
            os << "Filename: " << getFilename() << "\n";
            os << "Latitude: " << getLat() << "\n";
            os << "Longitude: " << getLong() << "\n";
        }

        /**
         * @brief Populate object from input stream produced by `writeToFile`.
         */
        void readFromFile(std::ifstream &is) override{
            Multimedia::readFromFile(is);
            std::string line;

            // information about the latitude
            std::getline(is, line);
            {
                std::stringstream ss(line);
                std::string key;
                std::getline(ss, key, ':');
                ss >> latitude;
            }

            std::getline(is, line);
            {
                std::stringstream ss(line);
                std::string key;
                std::getline(ss, key, ':');
                ss >> longitude;
            }
        };
    private:
        double latitude{};
        double longitude{};
        
        Photo(const std::string& name, const std::string& filename, double latitude, double longitude): Multimedia(name,filename){
            this->latitude=latitude;
            this->longitude=longitude;
        }
       
        friend class Data;
        friend class Factory;
};

#endif //PHOTO_H
