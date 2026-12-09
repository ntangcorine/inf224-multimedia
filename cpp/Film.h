/**
 * @file Film.h
 * @brief Film is a Video that contains multiple chapters.
 */

#ifndef FILM_H
#define FILM_H

#include <iostream>
#include <string>
#include "Multimedia.h"
#include "Video.h"

/**
 * @class Film
 * @brief A film that contains an array of chapter durations.
 */
class Film: public Video{
     private:
        unsigned int nbr=0;  //!< number of chapters
        unsigned int *chapters=nullptr;  //!< durations of chapters in seconds

        /**
         * @brief Constructor used internally to build a film with chapters.
         * @param name Film name
         * @param filename File path
         * @param size Video length
         * @param chap Pointer to chapter durations
         * @param nbr Number of chapters
         */
        Film(const std::string& name, const std::string& filename, unsigned int size, unsigned int *chap, unsigned int nbr):
        Video(name, filename,size){
            setChap(nbr, chap);
        }
        
        Film(const Film&) = delete;
        Film& operator=(const Film&) = delete;

        /** @brief Return class name for serialization. */
        std::string getClassType() const override {
            return "Film";
        }

        /** @brief Serialize film metadata and chapter list. */
        void writeToFile(std::ofstream &os) const override {
            if (!os) {
                std::cerr <<"Error opening the file for writing." << std::endl;
                return ;
            }
            os << "Name: " << getName() << std::endl;
            os << "Filename: " << getFilename() << std::endl;
            os << "Video_length: " << getVidlength() << std::endl;
            os << "Nbr_Chapters: " << nbr << std::endl;
            for (unsigned int i = 0; i < nbr; i++){
                os << "Chapter_" << (i + 1) << ": " << chapters[i] << std::endl;
            }
        }

        /** @brief Deserialize film data and allocate chapters array. */
        void readFromFile(std::ifstream &is) override{
            Video::readFromFile(is);

            std::string line;
            std::getline(is, line);
            {
                std::stringstream ss(line);
                std::string key;
                std::getline(ss, key, ':');
                ss >> nbr;
            }
            chapters = new unsigned int[nbr];
            for(unsigned int i = 0; i < nbr; i++)
            {
                std::getline(is, line);
                std::stringstream ss(line);
                std::string key;
                std::getline(ss, key, ':');
                ss >> chapters[i];
            }
        }
    public:   
        /** @brief Destructor frees chapters array. */
        ~Film(){std::cout << "\nJe suis le Film " << getName() << " et je viens d'être supprimé" << std::endl;
            delete[] chapters;}

        /** @brief Number of chapters. */
        const unsigned int getnbrChapters() const{
            return nbr;
        }
        /** @brief Pointer to chapter durations. */
        const unsigned int* getChapters() const{
            return chapters;
        }

        /**
         * @brief Set chapters from an external array (makes a copy).
         * @param new_nbrchap Number of chapters
         * @param newtable Pointer to durations
         */
        void setChap(const unsigned int new_nbrchap, const unsigned int *newtable){
            delete[] chapters;
            this->chapters=nullptr;
            this->nbr=0;
            if (new_nbrchap>0 && newtable!=nullptr){
                this->chapters=new unsigned int[new_nbrchap];
                this->nbr=new_nbrchap;
                for(unsigned int i=0;i<new_nbrchap;i++){
                    chapters[i]=newtable[i];
                }
            }
            else if (new_nbrchap>0 && newtable==nullptr){
                throw std::invalid_argument("chapitres invalides");
            }
        }

        /** @brief Print chapter durations. */
        void showChapters (std::ostream& os) const {
            os << "Number_of_chapters: " << nbr << "\n";
            for (unsigned int i = 0; i < nbr; i++) {
                os << "Chapter_ " << (i+1) << " : " << chapters[i] << "\n";};
        }

        /** @brief Display film metadata including chapters. */
        void showMultimedia (std::ostream& os) const override {
            Video::showMultimedia(os);
            if (nbr>0 && chapters!=nullptr){
                os << "Chapters : \n";
                for (unsigned int i=0;i<nbr;i++){
                    os << "  Chapter "<< i+1 <<": "<< chapters[i]<<" seconds\n";
                }
            }
            else {
                os << "No chapters\n";
            }
        };

        void playMultimedia() const override{
            Video::playMultimedia();
        };
        
        friend class Data;
        friend class Factory;
};

#endif //FILM_H