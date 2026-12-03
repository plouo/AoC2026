#ifndef __FICHIERS__
#define __FICHIERS__
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "vector.h"
//typedef int stringvector;
//void pushsv(stringvector* v, char* x);
void extract_lines(char* path, stringvector* vect, int max_char);

char** bad_extract_lines(char* path, int nb_lines, int max_char);

void extract_lines2(char* path, stringvector* vect);
#endif