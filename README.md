# Multimedia Set-Top Box - INF224 TP Project
# Student Name: NTANG MADE Corine Therecia

## Project Overview
This project implement a C++ application for multimedia files, which can display, play and manage photos, videos and films or groups of these. This application includes a server and a client communicating through the TCP/IP. 

The client interface is a java swing remote control with various commands to enable the user to access the different multimedia and groups of multimedia.

- The project is organized with two required folders: `cpp/` and `swing/`.
- Each part has its own `Makefile` and can be run independently with `make run`.
- Doxygen documentation is available with:
  ```bash
  doxygen Doxyfile
  ```

### In the cpp folder

- **`Multimedia.h/cpp`**: Base class for all multimedia objects
  - Attributes: name, filename
  - Methods: getName(), getFilename(), setName(), setFilename()
  - Virtual methods: showMultimedia(), playMultimedia() - Each subclass has it's own implementation of these methods

- **`Photo.h`**: Photo subclass
  - Additional attributes: latitude, longitude
  - Displays photos using imagej

- **`Video.h`**: Video subclass
  - Additional attribute: duration (vidlength)
  - Plays videos using mpv

- **`Film.h`**: Film class, a child of the class Video
  - Additional attributes: number of chapters (nbr), chapters
  - Displays chapter information

- **`Group.h`**: Template class for grouping multimedia objects
  - Uses `std::list<std::shared_ptr<T>>` for flexible storage
  - Possibility to create groups of a specific type or multi- typed groups

- **`Data.h`**: Central data management class
  - Manages all multimedia objects and groups
  - Uses `std::map` for efficient lookup by name
  - Provides methods to add, find, and play multimedia objects

  - **`Factory.h`**: Deserialization aiding class
    - Creates empty multimedia object of appropriate type, depending on the file from which the objects are read

- **`server.cpp`**: TCP server implementation
  - Handles client requests for multimedia operations
  - Commands: `show`, `play`, `find`, `list`, `delete`, `save`, `help`, `quit`

- **`client.cpp`**: TCP client implementation
  - Command-line interface for sending requests to server
  - Displays server responses


### In the swing folder

- **`MainWindow.java`**: Swing graphical remote control
  - Sends commands to the C++ server and displays responses
  - Includes actions for: `show`, `play`, `find`, `list`, `delete`, `save`, `help`, `quit`

- **`Client.java`**: Java TCP client helper
  - Manages connection and request/response communication with the server

## Build and Run

### C++
```bash
cd cpp
make
make run
```

## Architecture

### C++ Backend (`cpp/`)
- **Object Hierarchy & Polymorphism**: `Multimedia` abstract base class (`Multimedia.h/cpp`) with subclasses `Photo` (geolocation metadata), `Video` (duration), and `Film` (chapter durations array with safe copy/destruction).
- **Memory & Container Management**: `Group<T>` template using `std::shared_ptr` to prevent object slicing and manage shared lifetimes across multiple groups.
- **Persistence & Command Server**: `Data` (`std::map`-indexed catalog) + `Factory` deserialization helper + multi-threaded `TCPServer` (`ccsocket.h/cpp`, `tcpserver.h/cpp` by Eric Lecolinet) supporting Windows Winsock2 and POSIX sockets.
- **Supported TCP Protocol Commands**: `show <name>`, `play <name>`, `find <query>`, `list`, `delete <name>`, `save <file>`, `help`, `quit`, `shutdown`.

### Java Swing Client (`swing/`)
- `Client.java` — TCP socket client managing request/response framing over port `3331`.
- `MainWindow.java` — Swing remote control GUI with menu bar, toolbar actions, and response log.

## Build & Run

### Linux / macOS (`make`)
```bash
cd cpp && make && ./server
# In a second terminal:
cd swing && make && make run
```

### Windows (MinGW `g++` + JDK)
```powershell
New-Item -ItemType Directory -Force -Path build | Out-Null
g++ -std=c++11 -Wall cpp\server.cpp cpp\tcpserver.cpp cpp\ccsocket.cpp cpp\Multimedia.cpp -o build\server.exe -lws2_32 -lpthread
g++ -std=c++11 -Wall cpp\client.cpp cpp\ccsocket.cpp -o build\client.exe -lws2_32
g++ -std=c++11 -Wall cpp\main.cpp cpp\Multimedia.cpp -o build\set-top-box.exe
javac -encoding UTF-8 -d build swing\Client.java swing\MainWindow.java
```

Start the server (`build\server.exe`), then launch the Swing client (`java -cp build MainWindow`) or CLI client (`build\client.exe`).

## Verification

- Compiled all 4 C++/Java targets cleanly (`g++ 13.2.0` + `JDK 23.0.2`).
- Verified live TCP loopback (`127.0.0.1:3331`) end-to-end across `help`, `list`, `show`, `find`, error handling (`ERROR: unknown command`), `quit`, and Swing `MainWindow` initialization.

## Notes

- Media playback invokes external `imagej` (`Photo`) or `mpv` (`Video`) if installed on `PATH`.
- `ccsocket.*`, `tcpserver.*`, and `client.cpp` build on the Telecom Paris `INF224` starter socket library by Eric Lecolinet.

## Questions Answered (TP-C++.html)

- **Step 1 – Startup**: Done
- **Step 2 – Base class**: Done (`Multimedia`)
- **Step 3 – Test program**: Done
- **Step 4 – Photos and videos**: Done (`Photo`, `Video`)
- **Step 5 – Uniform processing (polymorphism)**: Done
- **Step 6 – Films and arrays**: Done (`Film`, chapter management)
- **Step 7 – Object destruction and copy**: Done (safe memory behavior)
- **Step 8 – Groups**: Done (`Group` management and display)
- **Step 9 – Automatic memory management**: Done (`shared_ptr`)
- **Step 10 – Coherent data management**: Done (`Data` with maps)
- **Step 11 – Client/server**: Done (C++ TCP server + clients)
- **Step 12 – Serialization/deserialization**: Done (save/load support) with Factory.h to help in deserialization
- **Step 13 – Error handling**: Partially done 

## Short Answers to Key TP Questions

- **Why can the base class no longer be instantiated?**
  - Because `playMultimedia()` is polymorphic and implemented in subclasses; the base class acts as an abstract parent.

- **What enables uniform treatment of Photo/Video/Film?**
  - Runtime polymorphism through pointers to the base class.

- **Why store pointers in collections?**
  - To avoid object slicing and preserve polymorphic behavior.

- **Why use `shared_ptr`?**
  - To automate memory management when one object belongs to multiple groups/containers.

