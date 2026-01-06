#include <stdio.h>
#include <stdlib.h>
#include "iir.h"
#include "fir.h"
#include "fichiers.h"
#include "affichage.h"
#include "mesure.h"
#include "define.h"

/* -------------------------------------------------------------------------------------------------------------------------
* integrationTest Function is the function that test the entire project  
*-------------------------------------------------------------------------------------------------------------------------*/

void integrationTest(char* str)
{
    /* Var init */
    int filestate=0;
    absorp myAbsorp, iir_result;
    oxy myOxy;
    fir_data stockage = init_fir(); 
    iir_data last_iir_data = init_iir(); 
    mesure_data mes_data = init_mesure();
    FILE* file = initFichier(str); 
    do{
        myAbsorp = lireFichier(file,&filestate);
        myAbsorp = fir(myAbsorp, stockage);
        iir_result = iir(myAbsorp, &last_iir_data, iir_result);
        myOxy = mesure(iir_result, &mes_data, myOxy);
        affichage(myOxy); 
        /*printf("Sp02 = %d and Pouls = %d\n", myOxy.spo2, myOxy.pouls);*/
    }while(filestate != EOF);
    
    /* Close and clean files */
    finFichier(file); 
    end_fir(stockage);
    end_mesure(mes_data); 
}