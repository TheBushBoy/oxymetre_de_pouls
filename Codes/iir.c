#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "fichiers.h"
#include "define.h"
#include "iir.h"


/* -------------------------------------------------------------------------------------------------------------------------
* iir Function get the data and do the maths, it returns a struct with the new values.
* Arguments are : Struct myAbsorp with the X data, struct last_x_data with the X[n-1] data and struct previous_result with y[n-1] 
*-------------------------------------------------------------------------------------------------------------------------*/

absorp iir(absorp myAbsorp, iir_data *last_x_data, absorp previous_result){

	/* Init struct that we'll modify */
	absorp result; 
	
	/* Calcul : Actual value x[n] - Previous value x[n-1] + (alpha x Previous iir value y[n-1]) */
	result.acr = myAbsorp.acr - last_x_data->Previous_xAcr + (0.992 * previous_result.acr);
	result.acir = myAbsorp.acir - last_x_data->Previous_xAcir + (0.992 * previous_result.acir);
	

	/* Store the current X data in last_iir_data to use it in iir */
	*last_x_data = data_storage(myAbsorp);

	/* Return the result struct with the filtered data */
	
    return result;
}



/* -------------------------------------------------------------------------------------------------------------------------
* init_iir Function is a small function that init 2 floats to store the X values.
* Returns a struct with 2 floats inside 
*
* data_storage uses the current data in the loop and store it inside the floats, until it is used by the iir func°.
*-------------------------------------------------------------------------------------------------------------------------*/

iir_data init_iir(){
    iir_data init; 
    init.Previous_xAcr = 0; 
    init.Previous_xAcir = 0;
    return init; 
}

iir_data data_storage(absorp previous_data){
    iir_data data; 
    data.Previous_xAcr = previous_data.acr; 
    data.Previous_xAcir = previous_data.acir;
    return data; 
}



/* -------------------------------------------------------------------------------------------------------------------------
* iirTest Function is the function that test iir. 
* Returns a struct with the last values calculated.
*-------------------------------------------------------------------------------------------------------------------------*/

absorp iirTest(char* str)
{
	/* Files init */
	int filestate=0;
	absorp data;
	absorp Origin; 
	FILE* file = initFichier(str);
	
	/* Data storage init */
	iir_data last_iir_data = init_iir(); 

	/* while we do not reach the end of the file */  
	do{
		Origin = lireFichier(file,&filestate);
		data = iir(Origin, &last_iir_data, data);
	}while(filestate != EOF);
	finFichier(file);
	return data;
}
