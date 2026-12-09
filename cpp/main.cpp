//
// main.cpp
// Created on 21/10/2018
//

#include <cstdio>
#include <iostream>
#include <string>
#include "Data.h"

static void banner(const std::string& title) {
    std::cout << "\n========== " << title << " ==========" << std::endl;
}

int main()
{
    Data data({}, {});

    banner("1) Create multimedia objects");
    auto photoParis = data.addPhoto("photo_paris", "assets/photo_paris.jpg", 48.8566, 2.3522);
    auto videoTour = data.addVideo("video_tour", "assets/video_tour.mp4", 180);
    unsigned int filmChapters[] = {45, 35, 50, 40};
    auto filmReine = data.addFilm("la reine", "assets/la_reine.mp4", 170, filmChapters, 4);
    std::cout << "Objects created: photo_paris, video_tour, la reine" << std::endl;

    banner("2) Create groups and add elements");
    data.addElementToGroup("favorites", photoParis);
    data.addElementToGroup("favorites", videoTour);
    data.addElementToGroup("favorites", filmReine);
    std::cout << "Group 'favorites' populated" << std::endl;

    banner("3) Show objects and groups");
    data.findByName("photo_paris");
    data.findByName("video_tour");
    data.findByName("la reine");
    data.findByName("favorites");
    data.findByName("does_not_exist");

    banner("4) Play multimedia objects");
    std::cout << "Trying to play photo_paris" << std::endl;
    data.playByName("photo_paris");
    std::cout << "Trying to play video_tour" << std::endl;
    data.playByName("video_tour");
    std::cout << "Trying to play la reine" << std::endl;
    data.playByName("la reine");

    banner("5) Serialize to file");
    const std::string saveFile = "multimedia_test_save.txt";
    data.save(saveFile);
    std::cout << "Saved to: " << saveFile << std::endl;

    banner("6) Deserialize into new Data instance");
    Data loaded({}, {});
    loaded.load(saveFile);
    std::cout << "Loaded from: " << saveFile << std::endl;

    banner("7) Verify loaded content");
    loaded.findByName("photo_paris");
    loaded.findByName("video_tour");
    loaded.findByName("la reine");
    loaded.findByName("favorites");
    std::cout << "(Expected: group not found, groups are not persisted in current implementation)" << std::endl;

    banner("8) Play loaded multimedia");
    loaded.playByName("photo_paris");
    loaded.playByName("video_tour");
    loaded.playByName("la reine");

    banner("9) End of test run");

    return 0;
}

        