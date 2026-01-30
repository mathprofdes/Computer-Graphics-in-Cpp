#  Created by Don Spickler  3/9/2023
#  Lazy Makefile for computer graphics Linux OS using the OpenGL/GLEW/SFML libraries.
#   - Compiles all .cpp files in the source directory and links with OpenGL/GLEW/SFML libraries.
#   - Removes the object files at the end.
#   - Executable filename is the filename of the directory the source code is in, with no extension.
#   - All source code files are to be contained in the makefile directory.
#   - Options for run, clean, and rebuild.

CC = g++
CPPFLAGS = -g -Wall -DGLM_FORCE_RADIANS -I/usr/local/include/bullet
LDFLAGS = -lGLEW -lGL -lGLU -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -lBulletDynamics -lBulletCollision -lLinearMath
mkfile_path := $(abspath $(lastword $(MAKEFILE_LIST)))
current_dir := $(notdir $(patsubst %/,%,$(dir $(mkfile_path))))

$(current_dir) : *.cpp
	$(CC) $(CPPFLAGS) -c *.cpp
	$(CC) -o $(current_dir) *.o $(LDFLAGS)
	rm -f *.o

run:
	make
	./$(current_dir)

clean:
	rm -f core $(current_dir) *.o

rebuild:
	make clean
	make
