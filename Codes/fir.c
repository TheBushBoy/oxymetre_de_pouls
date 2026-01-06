#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "fir.h"
#include "fichiers.h"
#include "define.h"
#define NB_DATA 51 


/* 51 coeff tab to apply during the calculations */

float FIR_TAPS[51]={1.4774946e-019,1.6465231e-004,3.8503956e-004,7.0848037e-004,1.1840522e-003,1.8598621e-003,2.7802151e-003,3.9828263e-003,5.4962252e-003,7.3374938e-003,9.5104679e-003,1.2004510e-002,1.4793934e-002,1.7838135e-002,2.1082435e-002,2.4459630e-002,2.7892178e-002,3.1294938e-002,3.4578348e-002,3.7651889e-002,4.0427695e-002,4.2824111e-002,4.4769071e-002,4.6203098e-002,4.7081811e-002,4.7377805e-002,4.7081811e-002,4.6203098e-002,4.4769071e-002,4.2824111e-002,4.0427695e-002,3.7651889e-002,3.4578348e-002,3.1294938e-002,2.7892178e-002,2.4459630e-002,2.1082435e-002,1.7838135e-002,1.4793934e-002,1.2004510e-002,9.5104679e-003,7.3374938e-003,5.4962252e-003,3.9828263e-003,2.7802151e-003,1.8598621e-003,1.1840522e-003,7.0848037e-004,3.8503956e-004,1.6465231e-004,1.4774946e-019};


/* -------------------------------------------------------------------------------------------------------------------------
* fir Function get the data and do the calculations, it returns a struct with the new values.
* Arguments are : Struct myAbsorp with the X data, struct stockage to store all the X's in tabs 
*-------------------------------------------------------------------------------------------------------------------------*/

absorp fir(absorp myAbsorp, fir_data stockage){  
    
    /* Initialization of counters and result struct */ 
    int i=0, k=0;
    absorp result;

    /* Store the value from the file in 1st place in our tab */
    stockage.xAcr[0] = myAbsorp.acr; 
    stockage.xAcir[0] = myAbsorp.acir; 
    
    /* Making sure the result struct is empty */
    result.acr=0;
    result.acir=0; 
     
    /* Addition of 51 values, so we use a FOR from 0 to 50 */
    for (i = 0 ; i < NB_DATA; i++)
        {    
            /* Add every coefficient multiplied by its corresponding data from the 51 currently stored in our tabs */       
            result.acr += FIR_TAPS[i] * stockage.xAcr[i];
            result.acir += FIR_TAPS[i] * stockage.xAcir[i]; 
        }
    /* We shift every data in the tab : 0 to 50 direction
    *  Go from 50 because if we start from zero the new value will be crushed by the old ones */
    for(k=49; k>=0; k--){
        stockage.xAcr[k+1] = stockage.xAcr[k];
        stockage.xAcir[k+1] = stockage.xAcir[k];      
    }

    /* Making sure dcir and dcr values are returned */
    result.dcir = myAbsorp.dcir; 
    result.dcr = myAbsorp.dcr;
    
    /* Return the result struct with the filtered data if data is correct (the last line isn't so no return) */
    if(result.dcr!=0)
    {
        return result;
    }
    
}

/* ---------------------------------------------------------
* init_fir Function allocate the memory to store 51 datas
* Returns a struct of 2 floats* with space for 51 values. 
*----------------------------------------------------------*/

fir_data init_fir(){
    fir_data init; 
    init.xAcr = malloc(51*sizeof(float)); 
    init.xAcir = malloc(51*sizeof(float));
    return init; 
}

void end_fir(fir_data end){
    free(end.xAcr);
    free(end.xAcir); 
}


/* -------------------------------------------------------------------------------------------------------------------------
* firTest Function is the function that test fir. 
* Returns a struct with the last values calculated.
*-------------------------------------------------------------------------------------------------------------------------*/

absorp firTest(char* str){
    
    /* Files init */
    int filestate=0;
    absorp data;

    /* We need to exclude the last values that are not good, so we store the previous ones to return them */
    //absorp temp_val; 
    FILE* file = initFichier(str);
    
    /* Data storage init, create 2 tabs[51] */
    fir_data stockage = init_fir();
    
    /* while we do not reach the end of the file */
    do
    {
        data = lireFichier(file,&filestate);
        data = fir(data, stockage);
        
    }while(filestate != EOF);
    finFichier(file);

    /* Return struct with last values filtered fir */
    return data;
}