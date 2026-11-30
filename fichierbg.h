void extract_lines(char* path, stringvector* vect);
void extract_lines(char* path, stringvector* vect)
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

/*adaptatif*/
