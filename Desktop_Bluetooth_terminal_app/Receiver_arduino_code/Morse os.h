#include<Arduino.h>
#include <SoftwareSerial.h>
#define lampa PD2
#define max_buff_lgth 300
#define max_sbuff_lgth 50
class Morse
{
public:
    Morse();
    int translate(char raw);
    int tell_msg(char*src, int lgth);
    int check_buffer(SoftwareSerial*);
    int check_buffer();
    unsigned long runtime;
    int sizeoftranslated;
    char* translated;
private:
    const int code[26][4] = { {1,2,},{2,1,1,1,},{2,1,2,1,},{2,1,1,},{1,},{1,1,2,1,},{2,2,1,},{1,1,1,1,},{1,1,},{1,2,2,2,},{2,1,2,},{1,2,1,1,},{2,2,},{2,1,},{2,2,2,},{1,2,2,1,},{2,2,1,2,},{1,2,1,},{1,1,1,},{2,},{1,1,2,},{1,1,1,2,},{1,2,2,},{2,1,1,2,},{2,1,2,2,},{2,2,1,1,}};
    const int code_n[10][5] = { {2,2,2,2,2,},{1,2,2,2,2,},{1,1,2,2,2,},{1,1,1,2,2,},{1,1,1,1,2,},{1,1,1,1,1,},{2,1,1,1,1,},{2,2,1,1,1,},{2,2,2,1,1,},{2,2,2,2,1} };
    const int code_i[13][6] = { {2,2,1,1,2,2,},{1,2,1,2,1,2,},{2,1,2,1,2,2,},{1,2,2,2,2,1,},{1,2,1,1,2,1,},{1,2,1,2,1,},{2,2,2,1,1,1,},{2,1,1,2,1,},{1,1,2,2,1,1,},{2,1,2,2,1,},{2,1,2,2,1,2,},{2,1,1,1,2},{2,1,1,1,1,2} };
    void copy_code(int, int*, unsigned int);
    SoftwareSerial* Commstocheck;
    int dlugosc;
};
