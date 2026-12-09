/**
 * @file Data.h
 * @brief Container for in-memory multimedia and group objects with
 *        serialization support.
 */

#include <map>
#include <vector>
#include "Multimedia.h"
#include "Group.h"
#include "Photo.h"
#include "Video.h"
#include "Film.h"
#include <sstream>
#include "Factory.h"

using PPtr = std::shared_ptr<Photo>;
using VPtr = std::shared_ptr<Video>;
using FPtr = std::shared_ptr<Film>;
using GPtr = std::shared_ptr<Group<Multimedia>>;


/**
 * @class Data
 * @brief Stores multimedia objects and named groups, and provides helpers
 *        to add objects, serialize them to disk, and load them back.
 */
class Data {
    private:
        std::map<std::string, std::shared_ptr<Multimedia>> multimap ; //Multimedia objects
        std::map<std::string, GPtr> groupmap ; //Group objects
    public:
    /**
     * @brief Construct a Data container from existing maps.
     * @param mm Map of multimedia objects keyed by name
     * @param gm Map of groups keyed by name
     */
    Data(std::map<std::string, std::shared_ptr<Multimedia>> mm, std::map<std::string, GPtr> gm) : multimap{mm}, groupmap{gm} {}
    /** @brief Default destructor. */
    ~Data() = default;
    std::map<std::string, std::shared_ptr<Multimedia>> & getMultimap() { return multimap; }
    std::map<std::string, GPtr> & getGroupmap() { return groupmap; }

    /**
     * @brief Create and add a Photo to the container.
     * @return shared_ptr to the created Photo
     */
    PPtr addPhoto(const std::string& name, const std::string& filepath, double latitude, double longitude) {
        PPtr photo(new Photo(name, filepath, latitude, longitude));
        multimap.emplace(name, photo);
        return photo;
    }
    //Method to add a video object to the multimap
    /**
     * @brief Create and add a Video to the container.
     */
    VPtr addVideo(const std::string& name, const std::string& filepath, unsigned int size) {
        VPtr video (new Video(name, filepath, size));
        multimap.emplace(name, video);
        return video;
    }
    //Method to add a film object to the multimap
    /**
     * @brief Create and add a Film to the container.
     */
    FPtr addFilm(const std::string& name, const std::string& filepath, unsigned int size, unsigned int* chapters, unsigned int nbrchapters) {
        FPtr film (new Film(name, filepath, size, chapters, nbrchapters));
        multimap.emplace(name, film);
        return film;
    }
    //Method to add a an object to a group
    /**
     * @brief Add an element to an existing group, or create the group if needed.
     */
    void addElementToGroup(const std::string& groupname, const std::shared_ptr<Multimedia>& element) {
        auto groupIt = groupmap.find(groupname);
        if (groupIt != groupmap.end()) {
            groupIt->second->add(element);
        } else {//Group does not exist, so add it to the multimap and create a new group. If the element is already in the multimap, it will not be added again.
            if (multimap.find(element->getName()) == multimap.end()) {
                multimap.emplace(element->getName(), element);
                std::cout << "Added element " << element->getName() << " to multimap." << std::endl;
            }
            std::cout << "Creating new group since group " << groupname << " does not exist." << std::endl;
            auto newGroup = addGroup(groupname, {});
            newGroup->add(element);
            
            std::cout << "Added element to new group " << groupname << "." << std::endl;
        }
    }

    /**
     * @brief Create a new group with the provided elements.
     * @throws std::invalid_argument if a group with the same name exists.
     */
    GPtr addGroup(const std::string& groupname, const std::list<std::shared_ptr<Multimedia>>& elements) {
        if (groupmap.find(groupname) != groupmap.end()) {
            throw std::invalid_argument("Group with the same name already exists");
        }
        else {
            GPtr group(new Group<Multimedia>(groupname, elements));
            groupmap.emplace(groupname, group);
            return group;
    } }  
    //Method to find a group or a multimedia object by its name
    /**
     * @brief Find and display a multimedia item or group by name.
     */
    void findByName(const std::string& name) {
        auto multIt = multimap.find(name);
        if (multIt != multimap.end()) {
            std::cout << "Multimedia found: " << std::endl;
            multIt->second->showMultimedia(std::cout);
            return;
        }
        auto groupIt = groupmap.find(name);
        if (groupIt != groupmap.end()) {
            std::cout << "Group found: " << std::endl;
            groupIt->second->showGroupElements();
            return;}
        std::cout << "No multimedia or group found with the name: " << name << std::endl;
    }

    std::string showByName(const std::string& name) {
        auto multIt = multimap.find(name);
        if (multIt != multimap.end()) {
            std::ostringstream oss;
            multIt->second->showMultimedia(oss);
            return oss.str();
        }

        auto groupIt = groupmap.find(name);
        if (groupIt != groupmap.end()) {
            return "OK: group found " + name;
        }

        return "ERROR: no multimedia or group found with name " + name;
    }

    std::string playByName(const std::string& name) {
        auto multIt = multimap.find(name);
        if (multIt != multimap.end()) {
            std::cout << "Playing multimedia: " << std::endl;
            multIt->second->playMultimedia();
            return "OK: playing " + name;
        }
        std::cout << "No multimedia found with the name: " << name << std::endl;
        return "ERROR: no multimedia found with name " + name;
    }

    std::vector<std::string> listMultimediaNames() const {
        std::vector<std::string> names;
        names.reserve(multimap.size());
        for (const auto& entry : multimap) {
            names.push_back(entry.first);
        }
        return names;
    }

    std::vector<std::string> listGroupNames() const {
        std::vector<std::string> names;
        names.reserve(groupmap.size());
        for (const auto& entry : groupmap) {
            names.push_back(entry.first);
        }
        return names;
    }

    std::string deleteByName(const std::string& name) {
        auto multIt = multimap.find(name);
        if (multIt != multimap.end()) {
            for (auto& groupEntry : groupmap) {
                auto& elements = groupEntry.second->elements;
                elements.remove_if([&name](const std::shared_ptr<Multimedia>& media) {
                    return media && media->getName() == name;
                });
            }
            multimap.erase(multIt);
            return "OK: multimedia deleted " + name;
        }

        auto groupIt = groupmap.find(name);
        if (groupIt != groupmap.end()) {
            groupmap.erase(groupIt);
            return "OK: group deleted " + name;
        }

        return "ERROR: no multimedia or group found with name " + name;
    }

    std::string saveToFile(const std::string& file) {
        std::ofstream file_out(file);
        if(!file_out){
            return "ERROR: could not create file " + file;
        }
        file_out << multimap.size() << '\n';
        for (const auto& it : multimap){
            const auto& obj = it.second;
            file_out << obj->getClassType() << '\n';
            obj->writeToFile(file_out);
        }
        file_out.close();
        return "OK: saved to " + file;
    }
    

    /**
     * @brief Load objects from a serialized file produced by `save`.
     * @param file Path to the input file.
     */
    void load(const std::string &file){
        std::ifstream file_in(file);
        if (!file_in){
            std::cerr << "Unable to open the file" << std::endl;
            return;}
        size_t n;
        file_in >> n;
        file_in.ignore(); // consume newline after number

        for (size_t i = 0; i < n; ++i ){
            std::string className;
            std::getline(file_in, className);
            
            auto obj = Factory::create(className);
            if (obj){
                obj->readFromFile(file_in);
                multimap[obj->getName()] = obj;
            }
        }
        
        file_in.close();
    }

    /**
     * @brief Save all stored objects to a file in a simple textual format.
     * @param file Path to the output file.
     */
    void save( const std::string& file){
        std::ofstream file_out(file);
        if(!file_out){
            std::cerr << "Error creating the file " << file << std::endl;
            return;}
        file_out << multimap.size() << '\n';
        for (const auto& it : multimap){
            const auto& obj = it.second;
            file_out << obj->getClassType() << '\n';
            obj->writeToFile(file_out);
        }
        file_out.close();


    }

};
