# Project: Lab4

CPP  = clang++ -std=c++11
CC   = clang

OBJ  = Color.o main.o Point.o Poly.o Renderer.o SceneParser.o Camera.o GameTimer.o
LINKOBJ  = $(OBJ)

LIBS = -lxml++-2.6 -lxml2 -lpthread -lz -lm -lglibmm-2.4 -lgobject-2.0 -lsigc-2.0 -lglib-2.0 -L/opt/homebrew/lib -lSDL2 -lpthread -lSDL2_image -lGL -lGLU

INCS = `pkg-config --cflags sdl2 libxml++-2.6 libxml-2.0 glibmm-2.68 sigc++-2.0 glu`

CXXINCS = $(INCS)
BIN  = lab4
BINDIR = ../bin

CXXFLAGS = $(CXXINCS) -D_REENTRANT
CFLAGS = $(INCS) -D_REENTRANT

RM = rm -f
MV = mv

.PHONY: all all-before all-after clean clean-custom

all: all-before $(BIN) all-after


clean: clean-custom
	${RM} $(OBJ)

$(BIN): $(OBJ)
	$(CPP) -o $(BIN) $(LIBS) $(LINKOBJ)
	$(MV) $(BIN) $(BINDIR)

Color.o: Color.cc
	$(CPP) -c $(CXXFLAGS) Color.cc

main.o: main.cc
	$(CPP) -c $(CXXFLAGS) main.cc

Point.o: Point.cc
	$(CPP) -c $(CXXFLAGS) Point.cc

Poly.o: Poly.cc
	$(CPP) -c $(CXXFLAGS) Poly.cc

Renderer.o: Renderer.cc
	$(CPP) -c $(CXXFLAGS) Renderer.cc

SceneParser.o: SceneParser.cc
	$(CPP) -c $(CXXFLAGS) SceneParser.cc

Camera.o: Camera.cc
	$(CPP) -c $(CXXFLAGS) Camera.cc

GameTimer.o: GameTimer.cc
	$(CPP) -c $(CXXFLAGS) GameTimer.cc
