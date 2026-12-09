/**
 * @file Multimedia.h
 * @brief Base class for multimedia objects (photo, video, film).
 */

#ifndef MULTIMEDIA_H
#define MULTIMEDIA_H

#include <fstream>
#include <cstring>
#include <iostream>
#include <string>

/**
 * @class Multimedia
 * @brief Abstract base class representing a multimedia item.
 *
 * Provides common fields (name, filename) and a small interface for
 * showing, playing, serializing and deserializing multimedia objects.
 */
class Multimedia {
private:
    std::string name{};
    std::string name_obj{};

        // Constructor
    Multimedia(const std::string &name, const std::string &filename)
        : name{name}, name_obj{filename} {}

    friend class Data;
    friend class Video;
    friend class Photo;
    friend class Film;

    

public:
    /**
     * @brief Virtual destructor.
     *
     * Implementation prints a debug message when an object is destroyed.
     */
    virtual ~Multimedia() { std::cout << "\nJe suis le Multimedia " << getName() << " et je viens d'être supprimé" << std::endl; }
    // Getters
    const std::string &getName() const { return name; }
    const std::string &getFilename() const { return name_obj; }

    // Setters
    void setName(const std::string &name) { this->name = name; }
    void setFilename(const std::string &filename) { this->name_obj = filename; }

    /**
     * @brief Display the multimedia metadata to the given stream.
     * @param myoutstream Output stream to write the metadata to.
     */
    virtual void showMultimedia(std::ostream &myoutstream) const = 0;

    /**
     * @brief Play the multimedia (implementation is platform-dependent).
     */
    virtual void playMultimedia() const = 0;

    /**
     * @brief Serialize the object into the provided output stream.
     * @param os Output file stream to write into.
     */
    virtual void writeToFile(std::ofstream &os) const = 0;

    /**
     * @brief Deserialize the object from the provided input stream.
     * @param is Input file stream to read from.
     */
    virtual void readFromFile(std::ifstream &is) ;

    /**
     * @brief Return the runtime class type as a string (e.g. "Photo").
     */
    virtual std::string getClassType() const = 0;

    //define operator<< and operator>>
    friend std::ostream &operator<<(std::ostream &os, const Multimedia &m);
    friend std::istream &operator>>(std::istream &is, Multimedia &m);
    


};

#endif 



