CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
OBJ = Equipement.o PosteTravail.o Serveur.o EquipementReseau.o ParcInformatique.o main.o

gestion_parc: $(OBJ)
	$(CXX) $(OBJ) -o $@

$(OBJ): Equipement.h PosteTravail.h Serveur.h EquipementReseau.h ParcInformatique.h

clean:
	rm -f *.o gestion_parc