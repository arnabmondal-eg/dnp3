#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "dlc.h" 
#include "binaryHelper.h"
#include "dlc.h"

#ifndef application_header_h
#define application_header_h

// position in an input packet (assuming each index is 1 byte long)
#define APPLHDR_START 11

typedef struct application_header_sd {
    // application control bits (ac)
    uint8_t ac_fragment_sequence:4;
    uint8_t ac_unsolicited:1;
    uint8_t ac_appl_confirm:1;
    uint8_t ac_final:1;
    uint8_t ac_first:1;

    uint8_t application_function_code;

} __attribute__((packed)) application_header_st;

typedef struct inn_sd {
    // internal indications
    uint8_t inn1;
    uint8_t inn2;
} __attribute__((packed)) inn_st;

application_header_st application_header(uint8_t [], inn_st*, int*, dlc_st*, int*);
void print_application_header(application_header_st, inn_st, int);
void get_application_header(application_header_st);

#endif