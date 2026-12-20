//
//  main.c
//  sktroman
//
//  Created by 岡崎康浩 on 2022/07/16.
//
#include "devnag.h"

int     script_num = 0;
int     selected_script = 0;
char    script_code[20][12] = {"Devanagari","Bengali","Marathi","Telugu","","","","","","","","","","","","","","","",""};
typedef struct script_count{
    int script_code;
    int count;
} script_count;

unsigned char dev_u[2][4] = {{0xE0,0xA4,0x80,'\0'},{0xE0,0xA5,0xBF,'\0'}};
unsigned char ben_u[2][4] = {{0xE0,0xA6,0x80,'\0'},{0xE0,0xA7,0xBF,'\0'}};
unsigned char mal_u[2][4] = {{0xE0,0xB4,0x80,'\0'},{0xE0,0xB5,0xBF,'\0'}};
unsigned char tel_u[2][4] = {{0xE0,0xB0,0x80,'\0'},{0xE0,0xB1,0xBF,'\0'}};
unsigned char kan_u[2][4] = {{0xE0,0xB2,0x80,'\0'},{0xE0,0xB3,0xBF,'\0'}};
unsigned char sin_u[2][4] = {{0xE0,0xB6,0x80,'\0'},{0xE0,0xB7,0xBF,'\0'}};
unsigned char oli_u[2][4] = {{0xE0,0xAC,0x80,'\0'},{0xE0,0xAD,0xBF,'\0'}};
unsigned char gra_u[2][5] = {{0xF0,0x91,0x8C,0x80,'\0'},{0xF0,0x91,0x8D,0xBF,'\0'}};
unsigned char sid_u[2][5] = {{0xF0,0x91,0x96,0x80,'\0'},{0xF0,0x91, 0x97,0xBF,'\0'}};
unsigned char gur_u[2][4] = {{0xE0,0xA8,0x80,'\0'},{0xE0,0xA9,0xBF,'\0'}};
unsigned char nan_u[2][5] = {{0xF0,0x91,0xA6,0xA0,'\0'},{0xF0,0x91,0xA7,0xBF,'\0'}};
unsigned char sha_u[2][5] = {{0xF0,0x91,0x86,0x80,'\0'},{0xF0,0x91,0x87,0x9F,'\0'}};
int one_character(unsigned char str)
{
    if(str == '\0') return 0;
    if(str < 0x80) return 1;
    if(str < 0xE0) return 2;
    if(str < 0xF0) return 3;
    return 4;
}
void internal_buf_init( void )
{
    int i;
    for(i=0;i<2048;i++) internal_buf[i] = NULL;
}

int identify_char( unsigned char* script)
{
    int ret, re;
    if(script[0] == 0xE0){
        ret = strncmp((const char*)script,(const char*)dev_u[0],3);
        re = strncmp((const char*)script,(const char*)dev_u[1],3);
        if(ret >= 0 && re <= 0) return 0;
        ret = strncmp((const char*)script,(const char*)ben_u[0],3);
        re = strncmp((const char*)script,(const char*)ben_u[1],3);
        if(ret >= 0 && re <= 0) return 1;
        ret = strncmp((const char*)script,(const char*)mal_u[0],3);
        re = strncmp((const char*)script,(const char*)mal_u[1],3);
        if(ret >= 0 && re <= 0) return 2;
        ret = strncmp((const char*)script,(const char*)tel_u[0],3);
        re = strncmp((const char*)script,(const char*)tel_u[1],3);
        if(ret >= 0 && re <= 0) return 3;
        ret = strncmp((const char*)script,(const char*)kan_u[0],3);
        re = strncmp((const char*)script,(const char*)kan_u[1],3);
        if(ret >= 0 && re <= 0) return 4;
        ret = strncmp((const char*)script,(const char*)sin_u[0],3);
        re = strncmp((const char*)script,(const char*)sin_u[1],3);
        if(ret >= 0 && re <= 0) return 5;
        ret = strncmp((const char*)script,(const char*)oli_u[0],3);
        re = strncmp((const char*)script,(const char*)oli_u[1],3);
        if(ret >= 0 && re <= 0) return 6;
        ret = strncmp((const char*)script,(const char*)gur_u[0],3);
        re = strncmp((const char*)script,(const char*)gur_u[1],3);
        if(ret >= 0 && re <= 0) return 9;
    }
    if(script[0] == 0xF0){
        ret = strncmp((const char*)script,(const char*)gra_u[0],4);
        re = strncmp((const char*)script,(const char*)gra_u[1],4);
        if(ret >= 0 && re <= 0) return 7;
        ret = strncmp((const char*)script,(const char*)sid_u[0],4);
        re = strncmp((const char*)script,(const char*)sid_u[1],4);
        if(ret >= 0 && re <= 0) return 8;
        ret = strncmp((const char*)script,(const char*)nan_u[0],4);
        re = strncmp((const char*)script,(const char*)nan_u[1],4);
        if(ret >= 0 && re <= 0) return 10;
        ret = strncmp((const char*)script,(const char*)sha_u[0],4);
        re = strncmp((const char*)script,(const char*)sha_u[1],4);
        if(ret >= 0 && re <= 0) return 11;
    }
    return 50;
}

int identify_indic (const unsigned char* sample)
{
    unsigned char* bp;
    script_count count[10];
    int     code,code_ret,item,j,items,dummy,sample_count;
    item = 0;
    sample_count = 0;
    for(j=0;j<10;j++) {
        count[j].count = 0;
        count[j].script_code = -1;
    }
    bp = (unsigned char*)sample;
    while(sample_count < 40 && bp != NULL && *bp != '\0'){
        code = one_character(*bp);
        if(code < 3) {bp = bp + code;
            continue;
        }
        code_ret = identify_char( bp );
 //       printf("identify_char -> %d\n",code_ret);
        if(code_ret < 12){
            for(j=0;j<10;j++){
                if(count[j].script_code < 0 || count[j].script_code == code_ret){
                    count[j].script_code = code_ret;
                    count[j].count++;
                    if(j+1>item) item = j + 1;
                    break;
                }
            }
        }
        bp = bp + code;
        sample_count++;
    }
    if(item == 0) return -1;
//    printf("last item = %d\n",item);
    items = 0;
    dummy = -1;
    for(j=0;j<item;j++){
       // printf("count count[%d],code[%d]\n",count[j].count,count[j].script_code);
        if(items < count[j].count){
            dummy = count[j].script_code;
            items = count[j].count;
        }
    }
    return dummy;
}

unsigned char wide_to_lower( unsigned char in_char )
{
    if(char_flag == 0 && 'A' <= in_char && in_char <= 'Z'){
        char_flag = 0;
        return (in_char +('a'-'A'));
    }
    if(char_flag == 0 && (in_char == 0xc4 || in_char == 0xc5)){
        char_flag = 1;
        return in_char;
    }
    if(char_flag == 0 && in_char == 0xe1){
        char_flag = 4;
        return in_char;
    }
    if(char_flag == 4 && (in_char == 0xb9 || in_char == 0xb8)){
        char_flag -= 2;
        return in_char;
    }
    if(char_flag == 2){
        switch(in_char){
            case     0x9a:
            case     0x9c:
            case     0xb6:
            case     0xb8:
            case     0x84:
            case     0xac:
            case     0x8c:
            case     0xa2:
            case     0xa4:
            case     0x82:
            case     0x86:
                in_char += 1;
                break;
            default:break;
        }
        char_flag = 0;
        return in_char;
    }
    if(char_flag == 1){
        switch(in_char){
            case 0x80:
            case 0xaa:
            case 0xb0:
            case 0x9a:
            case 0xac:
                in_char += 1;
                break;
            default: break;
        }
        char_flag = 0;
        return in_char;
    }
    return in_char;
}

/*
 make_dvcode can be used for any letter.
 */
dvcode *make_dvcode(unsigned char *s, unsigned char *p, int mode)
{
    int j;
    dvcode  *tmp_dvcode;
    tmp_dvcode = malloc(sizeof(dvcode));
    if(tmp_dvcode == NULL){
        printf("The memory for Devanagari code is not enough!\n");
        return NULL;
    }
    tmp_dvcode->internal_sign = s[0];
    strcpy((char*)(tmp_dvcode->dv),(char*)s);
    strcpy((char*)(tmp_dvcode->rm),(char*)s);
    for(j=1;j<8;j++)tmp_dvcode->rm[j] = '\0';
    tmp_dvcode->dvmode = mode;
    tmp_dvcode->rm_length = (int)strlen((const char*)s);
    tmp_dvcode->dv_length = (int)strlen((const char*)s);
    for(j=0;j<6;j++)tmp_dvcode->byte[j] = NULL;
    tmp_dvcode->allograph = NULL;
    tmp_dvcode->comm = p;
    return tmp_dvcode;
}

int read_list( const char* cdir_name )
{
    FILE* def_file = NULL;
    unsigned char code;
    char        *file_name;
    int     rf, i, ci,j,comment;
    struct dvcode *tmp_list;
    //struct dvcode *next_list;
//    char def_file_name[64];
//    char full_def_file_name[MAX_DIR];
//    strcpy(def_file_name,"define_dev_list.tbl");
//    sprintf(full_def_file_name, "%s/%s",cdir_name, def_file_name);
    def_file = fopen((char*)cdir_name,"r");//fopen(full_def_file_name,"r");
    file_name = strrchr((char*)cdir_name, '/');
    file_name = file_name + 1;
    if(def_file == NULL){
       // printf("path = %s\n", full_def_file_name);
        printf("errno = %d\n", errno);
        printf("error = %s\n", strerror(errno));
        printf("Cannot open %s\n",file_name);
        printf("Plese place the file \"%s\" on your current directory\n",file_name);
        printf("where the input_file is placed\n");
        return 1;
    }
    rf = 0;
    i = 0;
    ci = 1;
    comment = 0;
    //next_list = NULL;
    tmp_list = NULL;
    while((signed char)(code = getc(def_file))!= EOF){
        if(code == '%') {
            rf = 0;
            comment = 1;
            continue;
        }
        if(code == '\n')
        {
            if(rf == 7){
                virama_mark[script_num].vi[i] = '\0';
                virama_mark[script_num].vi_length = i;
                rf = 0;
            }
            else{
                rf = 0;
                i = 0;
                comment = 0;
            }
            continue;
        }
        if(code == '\\' && rf == 0 && !comment){
            rf = 7;
            i = 0;
            continue;
        }
        if(code == '!' && rf == 0 && !comment)
        {
            rf = 5;
            i = 0;
            tmp_list = malloc(sizeof(dvcode));
            if(tmp_list == NULL){
                printf("The memory for Devanagari code is not enough!\n");
                return 1;
            }
            devnag[script_num][ci] = tmp_list;
            ci++;
            
            code = getc(def_file);
            switch(code){
                case '0': tmp_list->dvmode = 0;
                    break;
                case '1': tmp_list->dvmode = 1;
                    break;
                case '2': tmp_list->dvmode = 2;
                    break;
                case '3': tmp_list->dvmode = 3;
                    break;
                case '4': tmp_list->dvmode = 4;
                    break;
                case '5': tmp_list->dvmode = 5;
                    break;
                case '6': tmp_list->dvmode = 6;
                    break;
                case '7': tmp_list->dvmode = 7;
                    break;
                case '8': tmp_list->dvmode = 8;
                    break;
                case '9': tmp_list->dvmode = 9;
                    break;
                case 'n': tmp_list->dvmode = 10;
                    break;
                default:
                    printf("The format of Devanagari list is mistaken! dvmode = %c\n",code);
                    return 1;
            }
            for(j=0;j<7;j++) tmp_list->byte[j] = NULL;
            tmp_list->allograph = NULL;
            tmp_list->comm = NULL;
            tmp_list->read = 0;
            continue;
        }
        if(rf == 7)
        {
            virama_mark[script_num].vi[i] = code;
            i++;
            continue;
        }
        if(rf == 5 && code == '<'){
            i = 0;
            rf = 4;
            continue;
        }
        if(code == '?' && rf == 4){
            tmp_list->dv[i] = '\0';
            tmp_list->dv_length = i;
            i = 0;
            rf = 3;
            continue;
        }
        if(code == '>' && rf == 3)
        {
            tmp_list->rm[i] = '\0';
            tmp_list->rm_length = i;
            i++;
            while(i < 8){
                tmp_list->rm[i] = '\0';
                i++;
            }
            code = getc(def_file);
            tmp_list->internal_sign = code;
            rf = 1;
            continue;
        }
        if(rf == 4){
            tmp_list->dv[i] = code;
            i++;
            continue;
        }
        if(rf == 3){
            tmp_list->rm[i] = code;
            i++;
            continue;
        }
        if(rf == 0) continue;
    }
    tmp_list = make_dvcode(virama_mark[script_num].vi,NULL,15);
    devnag[script_num][0] = tmp_list;
    tmp_list = make_dvcode((unsigned char*)"?",NULL,9);
    devnag[script_num][ci] = tmp_list;
    ci++;
    tmp_list = make_dvcode((unsigned char*)"\n",NULL,0);
    devnag[script_num][ci] = tmp_list;
    ci++;
    tmp_list = make_dvcode((unsigned char*)"<",NULL,7);
    devnag[script_num][ci] = tmp_list;
    ci++;
    tmp_list = make_dvcode((unsigned char*)"<",NULL,7);
    devnag[script_num][ci] = tmp_list;
    ci++;
    tmp_list = make_dvcode((unsigned char*)"!",NULL,9);
    devnag[script_num][ci] = tmp_list;
    ci++;
    tmp_list = make_dvcode((unsigned char*)"\t",NULL,8);
    devnag[script_num][ci] = tmp_list;
    ci++;
    devnag[script_num][ci] = NULL;
    code_num_real = ci;
    fclose(def_file);
    return 0;
}
/*
Preparation for making research tree. Sort the conversion table in lexicographical order. The return value is the number of entries in the conversion table
 */
int   maintree( void )
{
    int     code_index;
    int     i,j;
    code_index = 0;
    for(i=0;i<code_num_real;i++){
        for(j=0;j<code_num_real;j++){
            if(devnag[script_num][j]->read == 0 && memcmp(devnag[script_num][code_index]->rm,devnag[script_num][j]->rm,7) < 0){
                code_index = j;
            }
        }
        temp_order[script_num][i] = code_index;
        devnag[script_num][code_index]->read = 1;
        for(j=0;j<code_num_real;j++){
            if(devnag[script_num][j]->read == 0) break;
        }
        code_index = j;
    }
    return i;
}
int     subtree(int start, int end, int d)
{
    int                 i, temp_i,temp_e,temp_d,temp_deepest,node[7];
    if(start == end ) return end;
    if(devnag[script_num][temp_order[script_num][start]]->rm_length < d) return start;
    node[0] = end;
    for(i=1;i<7;i++) node[i] = 0;
    temp_i = start + 1;
    temp_e = end;
    temp_d = d;
    temp_deepest = devnag[script_num][temp_order[script_num][start]]->rm_length;
    while(start+1 < end){
        temp_deepest = devnag[script_num][temp_order[script_num][start]]->rm_length;
        while(temp_d < temp_deepest){
            temp_i = start + 1;
            while(temp_i < temp_e)
            {
                if(devnag[script_num][temp_order[script_num][start]]->rm[temp_d]!= devnag[script_num][temp_order[script_num][temp_i]]->rm[temp_d]){
                    devnag[script_num][temp_order[script_num][start]]->byte[temp_d] = devnag[script_num][temp_order[script_num][temp_i]];
                    node[temp_d] = temp_i;
                    //temp_deepest--;
                    break;// i++;
                }
                temp_i++;
            }
            temp_d++;
        }
        if(temp_i == end) return temp_i;
        temp_d--;
        while(temp_d > -1 && node[temp_d] == 0)temp_d--;
        //start = node[temp_d];
        while(temp_d > -1 && devnag[script_num][temp_order[script_num][start]]->rm_length < temp_d){
            temp_d--;}
            start = node[temp_d];
    }
    return temp_i;
}

/* Creating a research tree. The return value is a pointer to the root entry. */

dvcode*     maketree( void )
{
    static int i,result;
    int        j;
    unsigned char   b1;
    static int         st,depth;
    result = maintree();
    depth = 0;
    b1 = devnag[script_num][temp_order[script_num][0]]->rm[depth];
    st = 0;
    for(i=0;i<code_num_real;i++)
    {
        if(devnag[script_num][temp_order[script_num][i]]->dvmode == VOWEL_DE)
        {
            if(devnag[script_num][temp_order[script_num][i]]->internal_sign == devnag[script_num][temp_order[script_num][i+1]]->internal_sign){
                devnag[script_num][temp_order[script_num][i]]->allograph = devnag[script_num][temp_order[script_num][i+1]];}
            else{
                for(j=0;j<code_num_real;j++){
                    if(devnag[script_num][temp_order[script_num][j]]->dvmode == VOWEL_IN && devnag[script_num][temp_order[script_num][j]]->internal_sign == devnag[script_num][temp_order[script_num][i]]->internal_sign){
                        devnag[script_num][temp_order[script_num][i]]->allograph = devnag[script_num][temp_order[script_num][j]];
                        break;
                    }
                }
            }
        }
        if(devnag[script_num][temp_order[script_num][i]]->rm[0] == b1) continue;
        devnag[script_num][temp_order[script_num][st]]->byte[0] = devnag[script_num][temp_order[script_num][i]];
        subtree(st,i,1);
        st = i;
        b1 = devnag[script_num][temp_order[script_num][i]]->rm[0];
    }
//   for(i=0;i<code_num_real;i++)
//        printf("rm:(%03d)->%03d: %s:[%02x:%02x:%02x:%02x]: addr1 = %s :addr2 = %s :addr3 = %s :addr4 = %s\n",i,temp_order[i],devnag[temp_order[i]]->rm,devnag[temp_order[i]]->rm[0],devnag[temp_order[i]]->rm[1],devnag[temp_order[i]]->rm[2],devnag[temp_order[i]]->rm[3],devnag[temp_order[i]]->byte[0]==NULL?"NULL":(char*)(devnag[temp_order[i]]->byte[0]->rm),devnag[temp_order[i]]->byte[1]==NULL?"NULL":(char*)(devnag[temp_order[i]]->byte[1]->rm),devnag[temp_order[i]]->byte[2]==NULL?"NULL":(char*)(devnag[temp_order[i]]->byte[2]->rm), devnag[temp_order[i]]->byte[3]==NULL?"NULL":(char*)(devnag[temp_order[i]]->byte[3]->rm));
    return devnag[script_num][temp_order[script_num][0]];
}

/*
 pre_search:
 */
dvcode*     pre_search( unsigned char lit_1){
    dvcode  *temp_dvcode;
    temp_dvcode = root_dvcode[selected_script];
    while(temp_dvcode != NULL){
        if(temp_dvcode->rm[0] == lit_1) return temp_dvcode;
        temp_dvcode = temp_dvcode->byte[0];
    }
    return NULL;
}
/*
 deeper_search:
 */
dvcode*     deeper_search( unsigned char *lit_seq, dvcode *mother, int d)
{
    if(mother == NULL) return NULL;
    if(d >= mother->rm_length) return mother;
    if(*(lit_seq+d)== mother->rm[d]){
        d++;
        return(deeper_search(lit_seq, mother,d));
    }
    else{
        return(deeper_search(lit_seq,mother->byte[d],d));
    }
}

int read_buf(int ip)
{
    dvcode  *temp_list;
    int     temp_ip, i, len;
    unsigned char   temp_char;
    unsigned char   temp_seq[8];
   // unsigned char*   comm_seq;
    temp_ip = ip;
    temp_char = ori_buf[temp_ip];
    temp_list = pre_search(temp_char);
    if(temp_list == NULL){
        len = one_character(temp_char);
        for(i=0;i<len;i++) temp_seq[i] = ori_buf[temp_ip+i];
        temp_seq[i] = '\0';
        temp_list = make_dvcode(temp_seq, (unsigned char*)"", NON_ROMANIZE + len);
        if(temp_list != NULL){
            internal_buf[inbuf] = temp_list;
            inbuf++;
        }
        else{
            printf("The memory for reading buffer is not enough!\n");
        }
        printf("%s is not romanized Sanskrit in %s.\n", temp_seq,script_code[selected_script]);
        return temp_ip + i;
    }
    len = temp_list->rm_length;
    for(i=0;i<len;i++) temp_seq[i] = ori_buf[temp_ip+i];
    temp_seq[len] = '\0';
    temp_list = deeper_search(temp_seq, temp_list, 1);
    if(temp_list == NULL){
        len = one_character(temp_char);
        for(i=0; i < len; i++) temp_seq[i] = ori_buf[temp_ip+i];
        temp_seq[i+1] = '\0';
        temp_list = make_dvcode(temp_seq, (unsigned char*)"", NON_ROMANIZE + len);
        if(temp_list != NULL){
            internal_buf[inbuf] = temp_list;
            inbuf++;
        }
        else{
            printf("The memory for reading buffer is not enough!\n");
        }
        printf("%s is not romanized Sanskrit in %s.\n", temp_seq,script_code[selected_script]);
        return temp_ip + i;
    }
    internal_buf[inbuf] = temp_list;
    inbuf++;
    temp_ip = ip + temp_list->rm_length;
    return temp_ip;
}

dvcode* search_roman( unsigned char* indic, int script)
{
    dvcode *temp_dvicode;
    unsigned char* temp_indic;
    unsigned char  non_indic[10];
    int         i,code;
    temp_indic = indic;
    code = one_character(*temp_indic);
    if(code == 0) return NULL;
    if(code < 3){
        strncpy((char*)non_indic,(char*)temp_indic,code);
        temp_dvicode = make_dvcode(non_indic,NULL,NON_ROMANIZE+code);
        return temp_dvicode;
    }
    i = 0;
    while(devnag[script][i] != NULL){
        if(!strncmp((char*)devnag[script][i]->dv,(char*)temp_indic,code)){
            return devnag[script][i];
        }
        i++;
    }
    strncpy((char*)non_indic,(char*)temp_indic,code);
    temp_dvicode = make_dvcode(non_indic,NULL,NON_ROMANIZE+code);
    return temp_dvicode;
}

int write_devnag(int i_ip)
{
    int     temp_mode, tmp_i_ip;
    dvcode  *tmp_vowel;
    dvcode  *tmp_anu;
    temp_mode = internal_buf[i_ip]->dvmode;
    if(temp_mode > 20){
        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dvmode - 10);
        write_ip = write_ip + (internal_buf[i_ip]->dvmode - NON_ROMANIZE);
     //   free(internal_buf[i_ip]->comm);
        free(internal_buf[i_ip]);
        return i_ip + 1;
    }
    switch(temp_mode){
        case INDEPEND: strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
            write_ip = write_ip + internal_buf[i_ip]->dv_length;
            return i_ip + 1;
            break;
        case CONSONANT:
            if(internal_buf[i_ip + 1]==NULL){
                strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                write_ip = write_ip + internal_buf[i_ip]->dv_length;
                strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                write_ip = write_ip + virama_mark[selected_script].vi_length;
                return i_ip + 1;
                break;
            }
            switch(internal_buf[i_ip + 1]->dvmode){
            case SHORT_A:
                strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                write_ip = write_ip + internal_buf[i_ip]->dv_length;
                return i_ip + 2;
                break;
            case VOWEL_DE:
                strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                write_ip = write_ip + internal_buf[i_ip]->dv_length;
                tmp_vowel = internal_buf[i_ip + 1]->allograph;
                strncpy((char*)write_ip,(char*)(tmp_vowel->dv),tmp_vowel->dv_length);
                write_ip = write_ip + tmp_vowel->dv_length;
                return i_ip + 2;
                break;
            case SPACE: tmp_i_ip = 1;
                while(internal_buf[i_ip+tmp_i_ip] != NULL && internal_buf[i_ip+tmp_i_ip]->dvmode == SPACE) tmp_i_ip++;
                    if(internal_buf[i_ip+tmp_i_ip] == NULL){
                        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                        write_ip = write_ip + internal_buf[i_ip]->dv_length;
                        strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                        write_ip = write_ip + virama_mark[selected_script].vi_length;
                        return i_ip + 1;
                        break;
                    }
                switch(internal_buf[i_ip+tmp_i_ip]->dvmode){
                    case SHORT_A:
                        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                        write_ip = write_ip + internal_buf[i_ip]->dv_length;
                        return i_ip + tmp_i_ip + 1;
                        break;
                    case VOWEL_DE:
                        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                        write_ip = write_ip + internal_buf[i_ip]->dv_length;
                        tmp_vowel = internal_buf[i_ip + tmp_i_ip]->allograph;
                        strncpy((char*)write_ip,(char*)(tmp_vowel->dv),tmp_vowel->dv_length);
                        write_ip = write_ip + tmp_vowel->dv_length;
                        return i_ip + tmp_i_ip + 1;
                        break;
                    case CONSONANT:
                        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                        write_ip = write_ip + internal_buf[i_ip]->dv_length;
                        strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                        write_ip = write_ip + virama_mark[selected_script].vi_length;
                        return i_ip + tmp_i_ip;
                        break;
                    default:
                        strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                        write_ip = write_ip + internal_buf[i_ip]->dv_length;
                        strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                        write_ip = write_ip + virama_mark[selected_script].vi_length;
                        return i_ip + 1;
                }
                case ANUNASIKA:
                    strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                    write_ip = write_ip + internal_buf[i_ip]->dv_length;
                    strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                    write_ip = write_ip + virama_mark[selected_script].vi_length;
                    tmp_anu = internal_buf[i_ip+1];
                    tmp_i_ip = 2;
                        while(internal_buf[i_ip+tmp_i_ip] != NULL && internal_buf[i_ip+tmp_i_ip]->dvmode == SPACE) tmp_i_ip++;
                    if(internal_buf[i_ip+tmp_i_ip] == NULL) return i_ip+tmp_i_ip;
                    if(internal_buf[i_ip]->internal_sign != internal_buf[i_ip+tmp_i_ip]->internal_sign){
                        printf("The usage of anunasika is wrong!\n");
                        return i_ip+tmp_i_ip;
                    }
                    strncpy((char*)write_ip,(char*)(internal_buf[i_ip+tmp_i_ip]->dv),internal_buf[i_ip+tmp_i_ip]->dv_length);
                    write_ip = write_ip + internal_buf[i_ip+tmp_i_ip]->dv_length;
                    if(internal_buf[i_ip+tmp_i_ip+1]==NULL){
                        strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                        write_ip = write_ip + virama_mark[selected_script].vi_length;
                        return i_ip+tmp_i_ip+1;
                    }
                    if(internal_buf[i_ip+tmp_i_ip+1]->dvmode == SHORT_A){
                        strncpy((char*)write_ip,(char*)tmp_anu->dv,tmp_anu->dv_length);
                        write_ip = write_ip + tmp_anu->dv_length;
                        return i_ip+tmp_i_ip+2;
                    }
                    if(internal_buf[i_ip+tmp_i_ip+1]->dvmode == VOWEL_DE){
                        tmp_vowel = internal_buf[i_ip + tmp_i_ip + 1]->allograph;
                        strncpy((char*)write_ip,(char*)(tmp_vowel->dv),tmp_vowel->dv_length);
                        write_ip = write_ip + tmp_vowel->dv_length;
                        strncpy((char*)write_ip,(char*)tmp_anu->dv,tmp_anu->dv_length);
                        write_ip = write_ip + tmp_anu->dv_length;
                        return i_ip+tmp_i_ip+2;
                    }
                    printf("The usage of anunasika is wrong!\n");
                    return i_ip+tmp_i_ip+1;
                    
            default:
                strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
                write_ip = write_ip + internal_buf[i_ip]->dv_length;
                strncpy((char*)write_ip,(char*)virama_mark[selected_script].vi,virama_mark[selected_script].vi_length);
                write_ip = write_ip + virama_mark[selected_script].vi_length;
                return i_ip + 1;
                break;
        }
        default:
            strncpy((char*)write_ip,(char*)(internal_buf[i_ip]->dv),internal_buf[i_ip]->dv_length);
            write_ip = write_ip + internal_buf[i_ip]->dv_length;
            return i_ip = i_ip + 1;
    }
}

int prepare(const char* path)
{
    int ret;
    ret = read_list(path);
    if(ret == 1) return ret;
    root_dvcode[script_num] = maketree();
    return ret;
}


unsigned char *convert_text(const unsigned char *src)
{
    size_t pos = 0;
    size_t src_len;
    int lit, temp_char;
    int pt = 0;
    int con_flag = 0;
    unsigned char *dst;
    unsigned char *dst_pos;

    if (src == NULL) return NULL;

    src_len = strlen((const char *)src);

    dst = malloc(src_len * 3 + 1);
    if (dst == NULL) return NULL;

    dst[0] = '\0';
    dst_pos = dst;

    while ((lit = src[pos]) != '\0') {
        pos++;

        if (lit == '|' || lit == '/') {
            temp_char = lit;
            if (src[pos] == temp_char) {
                lit = src[pos];
                pos++;
                ori_buf[pt] = (unsigned char)lit;
                ori_buf[pt + 1] = (unsigned char)lit;
                ori_buf[pt + 2] = '\0';
            } else {
                ori_buf[pt] = (unsigned char)temp_char;
                ori_buf[pt + 1] = '\0';
            }
            pt = 0;
            con_flag = 1;
        }
        else if (lit == '.' || lit == '?' || lit == '!') {
            ori_buf[pt] = (unsigned char)lit;
            ori_buf[pt + 1] = '\0';
            pt = 0;
            con_flag = 1;
        }
        else if (con_flag == 0) {
            ori_buf[pt] = wide_to_lower((unsigned char)lit);
            pt++;
            continue;
        }

        read_ip = 0;
        inbuf = 0;
        while (ori_buf[read_ip] != '\0') {
            read_ip = read_buf(read_ip);
        }
        internal_buf[inbuf] = NULL;

        inbuf = 0;
        write_ip = conv_buf;
        while (internal_buf[inbuf] != NULL) {
            inbuf = write_devnag(inbuf);
        }
        *write_ip = '\0';
        strcpy((char *)dst_pos, (const char *)conv_buf);
        dst_pos += strlen((const char *)conv_buf);

        con_flag = 0;
    }
    
    if(pt > 0){
        ori_buf[pt] ='\0';
        read_ip = 0;
        inbuf = 0;
        while (ori_buf[read_ip] != '\0') {
            read_ip = read_buf(read_ip);
        }
        internal_buf[inbuf] = NULL;
        inbuf = 0;
        write_ip = conv_buf;
        while (internal_buf[inbuf] != NULL) {
            inbuf = write_devnag(inbuf);
        }
        *write_ip = '\0';

        strcpy((char *)dst_pos, (const char *)conv_buf);
        dst_pos += strlen((const char *)conv_buf);
        *dst_pos = '\0';
    }

    *dst_pos = '\0';
    return dst;
}

int  read_indic(unsigned char *text,int script_code)
{
    unsigned char* temp_bp;
    int   code, buf_bp, text_bp;
    dvcode *temp_indic;
    internal_buf_init();
    temp_bp = text;
    text_bp = 0;
    buf_bp = 0;
    code = one_character(*temp_bp);
    temp_indic = search_roman(temp_bp, script_code);
//    printf("temp_indic in read indic rm = %s dv = %s\n",temp_indic->rm,temp_indic->dv);
    while(temp_indic != NULL && temp_indic->dvmode != PERIOD){
        internal_buf[buf_bp] = temp_indic;
        text_bp = text_bp + code;
        buf_bp++;
        temp_bp = temp_bp + code;
        code = one_character(*temp_bp);
        temp_indic = search_roman(temp_bp,script_code);
//        printf("temp_indic in read indic rm = %s dv = %s mode = %d\n",temp_indic->rm,temp_indic->dv,temp_indic->dvmode);
    }
    if(temp_indic != NULL){
        internal_buf[buf_bp] = temp_indic;
        text_bp = text_bp + code;
    }
    return text_bp;
}

int interpret_indic(unsigned char *dst)
{
    int buf_bp, mode,dest_pos;
    unsigned char temp[10];
    dest_pos = 0;
    buf_bp = 0;
    while(internal_buf[buf_bp] != NULL)
    {
        mode = internal_buf[buf_bp]->dvmode;
        if(mode > 20){
            strncat((char*)dst,(char*)internal_buf[buf_bp]->rm,mode - NON_ROMANIZE);
            dest_pos = dest_pos + (mode - NON_ROMANIZE);
            free(internal_buf[buf_bp]);
            buf_bp++;
            if(internal_buf[buf_bp]!= NULL){
                mode = internal_buf[buf_bp]->dvmode;
            }
            else{
                return dest_pos;
            }
        }
        if(internal_buf[buf_bp]->dvmode == CONSONANT){
            if(internal_buf[buf_bp+1] == NULL){
                sprintf((char*)temp,"%sa",internal_buf[buf_bp]->rm);
                strncat((char*)dst,(char*)temp,internal_buf[buf_bp]->rm_length + 1);
                dest_pos = dest_pos + internal_buf[buf_bp]->rm_length + 1;
                return dest_pos;
            }
            else{
                mode = internal_buf[buf_bp+1]->dvmode;
                //printf("Before consonant: %d\n",internal_buf[buf_bp+1]->dvmode);
                switch(mode){
                    case VIRAMA:
                        strncat((char*)dst,(char*)internal_buf[buf_bp]->rm,internal_buf[buf_bp]->rm_length);
                        buf_bp++;
                        break;
                    case CONSONANT:
                    case COMMA:
                    case SHORT_A:
                    case PERIOD:
                        sprintf((char*)temp,"%sa",internal_buf[buf_bp]->rm);
                        strncat((char*)dst,(char*)temp,internal_buf[buf_bp]->rm_length + 1);
                        dest_pos = dest_pos + internal_buf[buf_bp]->rm_length + 1;
                        break;
                    case 21:
                    case 22:
                    case 23:
                    case 24:
                       // printf("space insert\n");
                        sprintf((char*)temp,"%sa",internal_buf[buf_bp]->rm);
                        strncat((char*)dst,(char*)temp,internal_buf[buf_bp]->rm_length + 1);
                        dest_pos = dest_pos + internal_buf[buf_bp]->rm_length + 1;
                        break;
                    default:
                        strncat((char*)dst,(char*)internal_buf[buf_bp]->rm,internal_buf[buf_bp]->rm_length);
                        dest_pos = dest_pos + internal_buf[buf_bp]->rm_length;
                }
            }
            
        }
        else{
            strncat((char*)dst,(char*)internal_buf[buf_bp]->rm,internal_buf[buf_bp]->rm_length);
            dest_pos = dest_pos + internal_buf[buf_bp]->rm_length;
        }
        buf_bp++;
    }
    return dest_pos;
}

unsigned char* write_roman( const unsigned char *text, int script_code)
{
    size_t src_len;
    int code;
    unsigned char *src;
    unsigned char *dst;
    unsigned char *dst_pos;
    if (text == NULL) return NULL;

    src_len = strlen((const char *)text);

    dst = malloc(src_len*2 + 1);
//    printf("write_roman src_len = %ld\n",src_len);
    if (dst == NULL) return NULL;
    src = (unsigned char*)text;
    dst_pos = dst;
    while(src != NULL && *src != '\0' )
    {
        code = read_indic(src, script_code);
        src = src + code;
        code = interpret_indic(dst);
        dst_pos = dst_pos + code;
 //       printf("dst = %s\n", dst);
    }
//    dst_pos[0] = '\0';
    return dst;
}

unsigned char* romanize( const unsigned char *indic)
{
    int script_code;
    unsigned char* result;
    
    script_code = identify_indic(indic);
//    printf("script_code = %d\n",script_code);
    result = write_roman(indic,script_code);
//    printf("\n result = %s\n",result);
    return result;
}

void free_text( unsigned char *p)
{
    free(p);
}
