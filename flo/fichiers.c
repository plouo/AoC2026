#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "fichiers.h"
#include "vector.h"


void extract_lines2(char* path, stringvector* vect)
{
    FILE* file = fopen(path,"r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n",path);
        return;
    }
    while (true)
    {
        charvector buff = createcv();
        char c=fgetc(file);
        while(c&&c!=EOF&&c!='\n') {
          pushcv(&buff,c);
          c=fgetc(file);
        }
        pushcv(&buff,'\0');
        pushsv(vect,buff.data);
        if(c==EOF) break;
    }
    fclose(file);
}

void extract_lines_sep(char* path, stringvector* vect, char sep)
{
    FILE* file = fopen(path,"r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n",path);
        return;
    }
    while (true)
    {
        charvector buff = createcv();
        char c=fgetc(file);
        while(c&&c!=EOF&&c!=sep) {
          pushcv(&buff,c);
          c=fgetc(file);
        }
        pushcv(&buff,'\0');
        pushsv(vect,buff.data);
        if(c==EOF) break;
    }
    fclose(file);
}

void extract_lines3(char* path, stringvector* vect)
{
    FILE* file = fopen(path,"r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n",path);
        return;
    }
    while (true)
    {
        charvector buff = createcv();
        char c=fgetc(file);
        while(c&&c!=EOF) {
          pushcv(&buff,c);
          c=fgetc(file);
          if(c == '\n')
                continue;
        }
        pushcv(&buff,'\0');
        pushsv(vect,buff.data);
        if(c==EOF) break;
    }
    fclose(file);
}



void extract_lines(char* path, stringvector* vect, int max_char)
{
    FILE* file = fopen(path,"r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n",path);
        return;
    }
    while (true)
    {
        char * buff = malloc(max_char);
        if(buff == NULL)
            fprintf(stderr,"erreur allocation d'un tableau de %d caratères dans la fonctino extract lines\n",max_char);
        char * res = fgets(buff,max_char,file);
        if(res == NULL)
        {
            free(buff);
            break;
        }
        pushsv(vect,buff);
    }
    fclose(file);
}


char** bad_extract_lines(char* path, int nb_lines, int max_char)
{
    FILE* file = fopen(path,"r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n",path);
        return NULL;
    }
    char ** tab = malloc(sizeof(char*)*nb_lines);
    for(int i = 0; i < nb_lines;i++)
    {
        char * buff = malloc(max_char);
        char * res = fgets(buff,max_char,file);
        if(res == NULL)
        {
            free(buff);
            break;
        }
        tab[i] = buff;
    }
    fclose(file);
}

//void pushsv(stringvector* v, char* x){}