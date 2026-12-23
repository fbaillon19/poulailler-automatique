# Essais du programme sur un Arduino et une porte simulés.
#   make -C code/essais          compile et lance tous les essais
#   make -C code/essais clean

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Istubs -I. -I$(SOURCES)
SOURCES  = ../poulailler_automatique

OBJETS = build/programme.o build/rotary_encoder.o build/simulateur.o build/essais.o
ENTETES = $(wildcard stubs/*.h) simulateur.h bascules.h $(SOURCES)/rotary_encoder.h

.PHONY: essais clean
essais: build/essais
	./build/essais

build/essais: $(OBJETS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJETS)

# Le .ino et rotary_encoder.cpp se compilent séparément : erreurActuelle n'y a
# pas le même type.
build/programme.o: programme.cpp $(SOURCES)/poulailler_automatique.ino $(ENTETES) | build
	$(CXX) $(CXXFLAGS) -c -o $@ programme.cpp

build/rotary_encoder.o: $(SOURCES)/rotary_encoder.cpp $(ENTETES) | build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build/%.o: %.cpp $(ENTETES) | build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build:
	mkdir -p build

clean:
	rm -rf build
