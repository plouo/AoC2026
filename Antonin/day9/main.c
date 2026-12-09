int cout(char c){
    int cout;
    if(c == '|'){
        cout = 2;
    }
    else if(c == '-'){
        cout = 3;
    }
    else if(c == 'F'){
        cout = 5;
    }
    else if(c == '7'){
        cout = 7;
    }
    else if(c == 'L'){
        cout = 11;
    }
    else if(c == 'J'){
        cout = 13;
    }
    else{
        cout = 0;
    }
    return cout;
}
int couttot(stringvector v){
    int facteurpos = 1;
    int res = 0;
    for(int i = 0; i<v.size; i++){
        for(int j=0; j<v.size; j++){
            facteurpos += i + j*1000;
            printf("Le facteur de position est : %d\n", facteurpos);
            printf("Le cout est : %d\n", cout(v.data[i][j]));
            res += facteurpos*cout(v.data[i][j]);
            facteurpos = 1;
        }
    }
    return res;
}
