##########################################
#
#  Exemple de Makefile
#  Eric Lecolinet - Reda Dehak - Telecom ParisTech 2015
#  INF224 - TP C++ - http://www.telecom-paristech.fr/~elc/inf224
#
##########################################

#
# Nom du programme
#
PROG = server
PROG_CLIENT = client
PROG_MAIN = set-top-box-multimedia

#
# Fichiers sources (NE PAS METTRE les .h ni les .o seulement les .cpp)
#
SOURCES = server.cpp tcpserver.cpp ccsocket.cpp Multimedia.cpp
SOURCES_CLIENT = client.cpp ccsocket.cpp
SOURCES_MAIN = main.cpp Multimedia.cpp

#
# Fichiers objets (ne pas modifier sauf si l'extension n'est pas .cpp)
#
OBJETS = ${SOURCES:%.cpp=%.o}
OBJETS_CLIENT = ${SOURCES_CLIENT:%.cpp=%.o}
OBJETS_MAIN = ${SOURCES_MAIN:%.cpp=%.o}

#
# Compilateur C++
#
CXX = c++

#
# Options du compilateur C++
#   -g pour debugger, -O optimise, -Wall affiche les erreurs, -I pour les headers
#   -std=c++11 pour C++11
# Exemple: CXXFLAGS= -std=c++11 -Wall -O -I/usr/local/qt/include
#
CXXFLAGS = -std=c++11 -Wall -g

#
# Options de l'editeur de liens
#
LDFLAGS = 

#
# Librairies a utiliser
# Exemple: LDLIBS = -L/usr/local/qt/lib -lqt
#
LDLIBS = -lpthread


##########################################
#
# Regles de construction/destruction des .o et de l'executable
# depend-${PROG} sera un fichier contenant les dependances
#
 
all: ${PROG} ${PROG_CLIENT} ${PROG_MAIN}

run: ${PROG}
	./${PROG}

run-server: ${PROG}
	./${PROG}

run-client: ${PROG_CLIENT}
	./${PROG_CLIENT}

run-main: ${PROG_MAIN}
	./${PROG_MAIN}

${PROG}: depend-${PROG} ${OBJETS}
	${CXX} -o $@ ${CXXFLAGS} ${LDFLAGS} ${OBJETS} ${LDLIBS}

${PROG_CLIENT}: depend-${PROG_CLIENT} ${OBJETS_CLIENT}
	${CXX} -o $@ ${CXXFLAGS} ${LDFLAGS} ${OBJETS_CLIENT} ${LDLIBS}

${PROG_MAIN}: depend-${PROG_MAIN} ${OBJETS_MAIN}
	${CXX} -o $@ ${CXXFLAGS} ${LDFLAGS} ${OBJETS_MAIN} ${LDLIBS}

clean:
	-@$(RM) *.o depend-${PROG} depend-${PROG_CLIENT} depend-${PROG_MAIN} core 1>/dev/null 2>&1

clean-all: clean
	-@$(RM) ${PROG} ${PROG_CLIENT} ${PROG_MAIN} 1>/dev/null 2>&1
  
tar:
	tar cvf ${PROG}.tar.gz ${SOURCES} ${SOURCES_CLIENT} ${SOURCES_MAIN}

# Gestion des dependances : creation automatique des dependances en utilisant 
# l'option -MM de g++ (attention tous les compilateurs n'ont pas cette option)
#
depend-${PROG}:
	${CXX} ${CXXFLAGS} -MM ${SOURCES} > depend-${PROG}

depend-${PROG_CLIENT}:
	${CXX} ${CXXFLAGS} -MM ${SOURCES_CLIENT} > depend-${PROG_CLIENT}

depend-${PROG_MAIN}:
	${CXX} ${CXXFLAGS} -MM ${SOURCES_MAIN} > depend-${PROG_MAIN}


###########################################
#
# Regles implicites
#

.SUFFIXES: .cpp .cxx .c

.cpp.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cxx.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.c.o:
	$(CC) -c (CFLAGS) $(INCPATH) -o $@ $<


#############################################
#
# Inclusion du fichier des dependances
#
-include depend-${PROG}
-include depend-${PROG_CLIENT}
-include depend-${PROG_MAIN}
