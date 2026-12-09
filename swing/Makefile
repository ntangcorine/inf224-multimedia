##########################################
#
#  Makefile Java Swing
#
##########################################

#
# Nom du programme principal
#
PROG = MainWindow

#
# Fichiers sources Java
#
SOURCES = Client.java MainWindow.java

#
# Fichiers classes Java
#
CLASSES = ${SOURCES:%.java=%.class}

#
# Compilateur/Runtime Java
#
JAVAC = javac
JAVA = java


##########################################
#
# Regles de construction/execution
#

.PHONY: all run run-client clean

all:
	${JAVAC} ${SOURCES}

run: all
	${JAVA} ${PROG}

run-client: all
	${JAVA} Client

clean:
	-@$(RM) *.class 1>/dev/null 2>&1
