#include "define.h"

absorp iir(absorp myAbsorp, iir_data *last_iir_data, absorp previous_result);

absorp iirTest(char* filename);

iir_data init_iir(); 

iir_data data_storage(absorp previous_data);

