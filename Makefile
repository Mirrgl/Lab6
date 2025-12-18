CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I/usr/include/postgresql
LDFLAGS = -lpq

TARGET = scientific_publications
DEMO_TARGET = demo
SOURCES = main.cpp database.cpp
DEMO_SOURCES = demo.cpp database.cpp
OBJECTS = $(SOURCES:.cpp=.o)
DEMO_OBJECTS = $(DEMO_SOURCES:.cpp=.o)

all: $(TARGET) $(DEMO_TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(DEMO_TARGET): $(DEMO_OBJECTS)
	$(CXX) $(DEMO_OBJECTS) -o $(DEMO_TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(DEMO_OBJECTS) $(TARGET) $(DEMO_TARGET)

install_deps:
	sudo apt-get update
	sudo apt-get install postgresql postgresql-contrib libpq-dev

setup_db:
	sudo -u postgres createdb scientific_publications
	sudo -u postgres psql -c "ALTER USER postgres PASSWORD 'your_password';"

.PHONY: all clean install_deps setup_db