/**
 * @file server.cpp
 * @brief TCP command server for multimedia control.
 *
 * Implemented commands:
 * - show <name>
 * - play <name>
 * - find <query>
 * - list
 * - delete <name>
 * - save <file>
 * - help
 * - quit
 * - shutdown
 */

#include <memory>
#include <string>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include "tcpserver.h"
#include "Data.h"  

const int PORT = 3331;

/**
 * @brief Server entry point.
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument values.
 * @return 0 on success, non-zero on startup failure.
 */
int main(int argc, char* argv[])
{

  TCPServer server([&](const std::string& request, std::string& response) {
    static Data data({}, {});

    // testing the server with some data
    static bool initialized = false;
    if (!initialized) {
        data.addPhoto("sample_photo", "path/to/photo.jpg", 48.8566, 2.3522);
        data.addVideo("sample_video", "path/to/video.mp4", 120);
        unsigned int chapters[] = {30, 40, 50};
        data.addFilm("sample_film", "path/to/film.mp4", 120, chapters, 3);
        initialized = true;
    }

    data.addPhoto("photo_paris", "assets/photo_paris.jpg", 48.8566, 2.3522);
    data.addVideo("video_tour", "assets/video_tour.mp4", 180);
    unsigned int filmChapters[] = {45, 35, 50, 40};
    data.addFilm("la reine", "assets/la_reine.mp4", 170, filmChapters, 4);  


   

    std::cout << "request: " << request << std::endl;

    if (request.empty()) {
      response = "ERROR: empty request";
      return true;
    }
    std::stringstream ss(request);
    std::string command, name;
    ss >> command;
    std::getline(ss >> std::ws, name);

    if ((command == "play" || command == "show"|| command == "find" || command == "delete" || command == "save") && name.empty()) {
      response = "ERROR: missing object name";
      return true;
    }

    if (command == "play") {
        std::cout << "Playing multimedia object: " << name << std::endl;
      response = data.playByName(name);
        
    } 
    else if (command == "show") {
      auto &multimap = data.getMultimap();
      auto multIt = multimap.find(name);
      if (multIt != multimap.end()) {
        std::ostringstream oss;
        multIt->second->showMultimedia(oss);
        response = oss.str();
      } else {
        auto &groupmap = data.getGroupmap();
        auto groupIt = groupmap.find(name);
        if (groupIt != groupmap.end()) {
          response = "OK: group found " + name;
        } else {
          response = "ERROR: no multimedia or group found with name " + name;
        }
      }
    } 
    else if (command == "find") {
      std::cout << "Finding multimedia objects/groups matching: " << name << std::endl;

      auto toLower = [](std::string value) {
        std::transform(value.begin(), value.end(), value.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return value;
      };

      const std::string needle = toLower(name);
      std::ostringstream oss;
      int matchCount = 0;

      auto &multimap = data.getMultimap();
      for (const auto &entry : multimap) {
        if (toLower(entry.first).find(needle) != std::string::npos) {
          ++matchCount;
          oss << "Multimedia: " << entry.first << '\n';
        }
      }

      auto &groupmap = data.getGroupmap();
      for (const auto &entry : groupmap) {
        if (toLower(entry.first).find(needle) != std::string::npos) {
          ++matchCount;
          oss << "Group: " << entry.first << '\n';
        }
      }

      if (matchCount == 0) {
        response = "ERROR: no multimedia or group matches query " + name;
      } else {
        response = "OK: " + std::to_string(matchCount) + " match(es) for \"" + name + "\"\n" + oss.str();
      }
    }
    else if (command == "list") {
      auto multimediaNames = data.listMultimediaNames();
      auto groupNames = data.listGroupNames();

      std::ostringstream oss;
      oss << "OK: multimedia(" << multimediaNames.size() << "), groups(" << groupNames.size() << ")\n";
      for (const auto& itemName : multimediaNames) {
        oss << "Multimedia: " << itemName << "\n";
      }
      for (const auto& groupName : groupNames) {
        oss << "Group: " << groupName << "\n";
      }
      response = oss.str();
    }
    else if (command == "delete") {
      response = data.deleteByName(name);
    }
    else if (command == "save") {
      response = data.saveToFile(name);
    }
    else if (command == "help") {
      response =
          "OK: commands:\n"
          "show <name>\n"
          "play <name>\n"
          "find <query>\n"
          "list\n"
          "delete <name>\n"
          "save <file>\n"
          "quit\n"
          "shutdown";
    }
    else if (command == "quit") {
        std::cout << "Client requested to close the connection." << std::endl;
        response = "OK: closing connection";
        return false;  
    } 
    else if (command == "shutdown") {
        std::cout << "Client requested to shut down the server." << std::endl;
        response = "OK: shutting down server";
        return false;  
    } 
    else {
        response = "ERROR: unknown command";
    }

    std::replace(response.begin(), response.end(), '\n', ';');
    std::replace(response.begin(), response.end(), '\r', ';');
    return true;
  });

  std::cout << "Starting Server on port " << PORT << std::endl;

  int status = server.run(PORT);
  if (status < 0) {
    std::cerr << "Could not start Server on port " << PORT << std::endl;
    return 1;
  }

  return 0;
}
