/**
 * @file Group.h
 * @brief Template container holding a collection of Multimedia-derived objects.
 */

#ifndef GROUP_H
#define GROUP_H

#include <iostream>
#include <list>
#include <string>
#include <memory>
#include "Multimedia.h"
#include "Video.h"
template <typename T>

/**
 * @class Group
 * @brief A named collection of multimedia elements.
 *
 * Minimal wrapper around a list of shared_ptr<T> where T is a Multimedia
 * derived type. Used by `Data` to organize items.
 */
class Group {
private:
    std::string name{};  //!< Group name.
    std::list<std::shared_ptr<T>> elements{};  //!< Stored elements.
public:
    /**
     * @brief Construct a group with a name and initial elements.
     * @param groupname Name of the group.
     * @param elements Initial list of multimedia elements.
     */
    Group( const std::string &groupname, const std::list<std::shared_ptr<T>>& elements) :  name(groupname), elements(elements)  {}
    /** @brief Default destructor. */
    virtual ~Group() = default;

    /** @brief Get group's name. */
    std::string const & getGroupName() const{return name; }

    /** @brief Show all elements contained by the group. */
    void showGroupElements() const{for (const auto & it : elements){it->showMultimedia(std::cout); }
    }

    /** @brief Add an element to the group. */
    void add(const std::shared_ptr<T>& element){ elements.push_back(element); }    
    friend class Data;

};
#endif //GROUP_H
