#include "application_header.h"

extern void byteToBinary(uint8_t input, char *binary);

const char APP_FUNCTION_CODES[37][30]= {
    "CONFIRM", "READ", "WRITE", "SELECT", "OPERATE", 
    "DIRECT OPERATE", "DIRECT OPERATE_NO_ACK", "IMMEDIATE FREEZE", "IMMEDIATE FREEZE_NO_ACK", "FREEZE CLEAR", 
    "FREEZE CLEAR_NO ACK", "FREEZE AT TIME", "FREEZE_AT_TIME_NO_ACK", "COLD RESTART", "WARM RESTART", 
    "INITIALIZE DATA", "INITIALIZE APPLICATION", "START APPLICATION", "STOP APPLICATION", "SAVE CONFIGURATION", 
    "ENABLE UNSOLICITED", "DISABLE UNSOLICITED", "ASSIGN CLASS", "DELAY MEASURE", "RECORD CURRENT TIME", 
    "OPEN FILE", "CLOSE FILE", "DELETE FILE", "GET FILE INFO", "AUTHENTICATE FILE", 
    "ABORT FILE", "ACTIVE CONFIGURATON","AUTHENTICATION REQUEST", "AUTHENTICATION ERROR","RESPONSE", 
    "UNSOLICITED RESPONSE", "AUTHENTICATE RESPONSE"
};

const char INN1_RESPONSES[8][15] = {
    "ALL STATIONS", "CLASS 1", "CLASS 2", "CLASS 3", 
    "NEED TIME", "LOCAL", "DEVICE TROUBLE", "RESTART"
};
const char INN2_RESPONSES[8][17] = {
    "BAD FUNCTION", "OBJECT UNKNOWN", "OUT OF RANGE", "BUFFER OVERFLOW", 
    "ALREADY EXECU", "BAD CONFIG", "RESERVED", "RESERVED"
};

application_header_st application_header(uint8_t frame[], inn_st *inn_sp, int *carret, dlc_st *dlc_sp, int *inn_active) {
    application_header_st appl_header_s;

    int dir = dlc_sp -> dir != 0 ? 1 : 0;
    
    memcpy(&appl_header_s, &frame[*carret], 2);
    *carret += 2;
    if(dir == 1) {
        *inn_active = 0;
    }
    else {
        memcpy(inn_sp, &frame[*carret], 2);    // if rtu to main, get inn bytes
        *carret += 2;
        *inn_active = 1;
    }

    return appl_header_s;
}

void print_application_header(application_header_st appl_header_s, inn_st inn_s, int inn_active) {
    printf("---- Application Header ----\n");

    // Application Control Byte

    printf("First: %02X\n", appl_header_s.ac_first);

    // 1. First Bit
    // TODO: Figure out what is the difference between appl header first and final vs transport header first and final
    if(appl_header_s.ac_first != 0) printf("First Fragment\n");
    else printf("Not First Fragment\n");

    // 2. Final Bit
    if(appl_header_s.ac_final != 0) printf("Final Fragment\n");
    else printf("Not Final Fragment\n");

    // 3. Application Confirm Bit
    if(appl_header_s.ac_appl_confirm != 0) printf("Application Confirmed\n");
    else printf("Application Not Confrimed\n");

    // 4. Unsolicited Bit
    if(appl_header_s.ac_unsolicited != 0) printf("Unsolicited\n");
    else printf("Not Unsolicited\n");

    // 5. Fragment Sequence
    printf("Fragment Sequence: %04X [%d]\n", appl_header_s.ac_fragment_sequence, appl_header_s.ac_fragment_sequence);


    // Application Function Code
    printf("Application Function Code: ");
    if(appl_header_s.application_function_code <= 33) {
        printf("%s\n", APP_FUNCTION_CODES[appl_header_s.application_function_code]);
    }
    else if(appl_header_s.application_function_code <= 131 && appl_header_s.application_function_code >= 129) {
        switch(appl_header_s.application_function_code) {
            case 0X81:
                printf("%s\n", APP_FUNCTION_CODES[34]);
                break;
            case 0x82:
                printf("%s\n", APP_FUNCTION_CODES[35]);
                break;
            case 0x83:
                printf("%s\n", APP_FUNCTION_CODES[36]);
                break;
            default:
                printf("NO MATCHING CODE\n");
        }
    }

    if(inn_active) {
        printf("Internal Indications:\n");
        uint8_t inn1_binary[8] = {0};
        uint8_t inn2_binary[8] = {0};

        uint8_t temp1 [] = {inn_s.inn1};
        uint8_t temp2 [] = {inn_s.inn2};


        hexToBinary(temp1, sizeof(temp1), (char*) inn1_binary);
        hexToBinary(temp2, sizeof(temp2), (char*) inn2_binary);

        printf("-- INN 1 --\n");
        for(int i = 0; i < 8; i++) {
            if(inn1_binary[i] == 1) printf("%s\n", INN1_RESPONSES[i]);
        }

        printf("-- INN 2 --\n");
        for(int i = 0; i < 8; i++) {
            if(inn2_binary[i] == 1) printf("%s\n", INN2_RESPONSES[i]);
        }
    }
}