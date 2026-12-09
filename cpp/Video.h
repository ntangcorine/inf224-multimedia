/**
 * @file Video.h
 * @brief Video multimedia type with a length in seconds.
 */

#ifndef VIDEO_H
#define VIDEO_H

#include <iostream>
#include <string>
#include "Multimedia.h"
#include <sstream>

/**
 * @class Video
 * @brief Represents a simple video (no chapters) and its length.
 */
class Video: public Multimedia{
    public:
        /** @brief Destructor prints a debug message. */
        ~Video(){std::cout << "\nJe suis la Video " << getName() << " et je viens d'être supprimée" << std::endl; }

        /** @brief Get video length in seconds. */
        int getVidlength() const { return this->vidlength; }

        /**
         * @brief Display video metadata.
         */
        void showMultimedia(std::ostream &os) const override {
            os<< "Name : " << getName()<< "\n"
              << "Filename : " << getFilename() <<"\n"
              <<"Video's length : "<<getVidlength()<<"\n";
        }

        /** @brief Play the video using the configured player. */
        void playMultimedia() const override{
            std::string finalpath = "mpv " + getFilename() + "&";
            system(finalpath.c_str()); 
        };

        /** @brief Return class name for serialization. */
        std::string getClassType() const override {
            return "Video";
        }

        /** @brief Serialize fields (name, filename, length). */
        void writeToFile(std::ofstream &os) const override {
            if (!os) {
                std::cerr <<"Error opening the file for writing." << std::endl;
                return ;
            }
            os << "Name: " << getName() << "\n";
            os << "Filename: " << getFilename() << "\n";
            os << "Video_length: " << getVidlength() << "\n";
        }

        /** @brief Deserialize fields written by `writeToFile`. */
        void readFromFile(std::ifstream &is) override{
            Multimedia::readFromFile(is);

            std::string line;
            std::getline(is, line);
            {
                std::stringstream ss(line);
                std::string key;
                std::getline(ss, key, ':');
                ss >> vidlength;
            }
        }

    private:
        int vidlength{};
        Video(std::string name, std::string filename, unsigned int size):Multimedia(name, filename){
            this->vidlength=size;
        };

        friend class Data;
        friend class Film;
        friend class Factory;
};

#endif //VIDEO_H