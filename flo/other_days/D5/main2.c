int main(void)
{
    /*stringvector sv = createsv();
    extract_lines_sep("input.txt",&sv,' ');
    for(int i = 0; i < sv.size; i++)
    {
        //printf("%s\n",sv.data[i]);
    }*/
    //char* tab1[] = {"[0->3]","[9]","[4]"};
    //char* tab2[] = {"[0->3]", "[/2]", "[9]", "[bksp]", "[oct]", "[*5]", "[1->9]", "[4]", "[*7]"};
    //char* tab3[] = {"[0->3]", "[/2]", "[9]", "[bksp]", "[oct]", "[*5]", "[1->9]", "[4]", "[*7]","[]"};

    char* tab1[] = {"[9]"};
    char* tab2[] = {"[9]","[*9]","[/2]","[1->9]","[oct]","[bksp]"};
    char* tab3[] = {"[9]","[*9]","[/2]","[1->9]","[oct]","[bksp]","[]"};
    
    char** tabs[8] = {tab1,tab2,tab3,tab3,tab3,tab3,tab3,tab3};
    int map[10000] = {0};
    map[0] = 1;
    //map[3] = 1;
    map[9] = 1;
    //map[4] = 1;
    int tabi[] = {0,0,0,0,0,0,0,0};
    int tab_mod[] = {1,6,7,7,7,7,7,7};
    int input;
    do{
        input = 0;
        for(int i = 0; i<8; i++)
        {
            int tmp = input;
            input = call(tabs[i][tabi[i]],input);
            if(input>=10000)
                input = tmp;
        }
        //printf("%d\n",input);
        map[input] = 1;
    }while(nxt_perm(tabi,tab_mod,8) != -1);

    int s = 0;
    for(int i = 0; i<1000; i++)
    {
        if(map[i] != 0)
            s+=i;
    }
    printf("%d",s);

    
    return 0;
}
