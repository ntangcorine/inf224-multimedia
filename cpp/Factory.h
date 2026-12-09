/**
 * @file Factory.h
 * @brief Simple factory used to create empty multimedia objects for
 *        deserialization.
 */

#include <memory>
#include <string>
#include "Multimedia.h"
#include "Photo.h"
#include "Video.h"
#include "Film.h"

/**
 * @class Factory
 * @brief Create empty instances by class name so `readFromFile` can fill them.
 */
class Factory {
public:
    /**
     * @brief Create an empty object of the appropriate type.
     * @param className Name returned by `getClassType()` (e.g. "Photo").
     * @return shared_ptr to a newly constructed object, or nullptr if unknown.
     */
    static std::shared_ptr<Multimedia> create(const std::string& className) {
        if (className == "Photo") return std::shared_ptr<Photo>(new Photo("", "", 0.0, 0.0));
        if (className == "Video") return std::shared_ptr<Video>(new Video("", "", 0));
        if (className == "Film")  return std::shared_ptr<Film>(new Film("", "", 0, nullptr, 0));
        return nullptr;
    }
};
