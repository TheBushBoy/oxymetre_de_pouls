#include "mesure.h"
#include "define.h"
#include "fichiers.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define SAMPLING_PERIOD_S    0.002

#ifndef MIN
#define MIN(a,b) (((a)<(b))?(a):(b))
#endif

#ifndef MAX
#define MAX(a,b) (((a)>(b))?(a):(b))
#endif


oxy mesureTest(char* str)
{
    oxy myOxy;
    absorp myAbsorp;
    int filestate=0;
    mesure_data mes_data = init_mesure();
    FILE* file = initFichier(str); 
    do{
        myAbsorp = lireFichier(file,&filestate);
        myOxy = mesure(myAbsorp, &mes_data, myOxy);
    }while(filestate != EOF);
    finFichier(file);
    return myOxy;
}

/* -------------------------------------------------------------------------------------------------------------------------
* init_mesure Function return initialize all the data of struct mesure_data
* It returns the necessary var to fill with data
*-------------------------------------------------------------------------------------------------------------------------*/

mesure_data init_mesure(){
    mesure_data data; 
    data.maxi_acr = 0.0;
    data.min_acr = 0.0;
    data.maxi_acir = 0.0;
    data.min_acir = 0.0; 
    data.periode = 1 ;
    data.count = 0.0;
    data.nouvelle_val = 0.0;
    data.dernier_signal = 0 ;
    data.nb_passage_zero = 0 ;
    data.Status = true;
    data.index_period=malloc(4*sizeof(float)); 
    return data; 
}

void end_mesure(mesure_data end){
    free(end.index_period);
}
/* -------------------------------------------------------------------------------------------------------------------------
* mesure Function get the data and do the calculations, it returns a struct with the new values.
* Arguments are : Struct myAbsorp with the X data, struct mesure_data, struct last_data
*-------------------------------------------------------------------------------------------------------------------------*/

oxy mesure(absorp myAbsorp, mesure_data *data, oxy last_data)
{
    /* Declarations */
    oxy oxyVal;
    oxy myOxy;
    float RsIR, spO2, pouls, ppAcr, ppAcir, mean=0.0, BPM=0;
    data->count++;   
    int i=0;  

    /* Search the min and max for acr and acir */
    data->maxi_acr = MAX(data->maxi_acr, myAbsorp.acr);
    data->maxi_acir = MAX(data->maxi_acir, myAbsorp.acir);
    
    data->min_acr = MIN(data->min_acr, myAbsorp.acr);
    data->min_acir = MIN(data->min_acir, myAbsorp.acir);

    /* cross 0 = half period --> 4 passage_0 = 2 periods */
    if (data->nb_passage_zero < 4)
    {
        /*If the new data cross 0, nb_passage_zero++ and counter ++ */
        if ((myAbsorp.acr > 0.0 && data->dernier_signal < 0.0) || (myAbsorp.acr < 0.0 && data->dernier_signal > 0.0))
        {   
            /* We use the same buffer than the fir funct°, but with 4 */
            data->index_period[0]=data->count-1; 
            data->nb_passage_zero++;
            for(i=2; i>=0; i--){
            data->index_period[i+1] = data->index_period[i];      
            }
        }
    } 
    
    /* if data crossed 0 more than 4 times */
    else 
    {
        /*Period calculation, we use a mean off the last data, divided by 2 */
        mean = (data->index_period[0])/2; 
        data->periode = mean * SAMPLING_PERIOD_S;
        data->count=1;
        data->nb_passage_zero=0; 
    }

    /* BPM calculation */
    pouls = (1/data->periode)*60;
    myOxy.pouls=(int)pouls; 
    /*Peak to peak values calculation (max - min) */
    ppAcr = data->maxi_acr - data->min_acr ;
    ppAcir = data->maxi_acir - data->min_acir ;
    
    /* Cannot divide by 0 so condition needed */
    if (myAbsorp.dcr == 0 && myAbsorp.dcir ==0)
    {
        //printf("Les valeurs de DCR et DCIR sont nulles, calcul du RSIR impossible...\n"); 
        myOxy.spo2 = last_data.spo2;
        myOxy.pouls = last_data.pouls ;
        data->Status = false;    
    }

    if (data->Status)
    {

        RsIR = (ppAcr/myAbsorp.dcr) / (ppAcir/myAbsorp.dcir);

        /* SP02 calculations with lead coef and origin y */
        if (RsIR>= 0.4 && RsIR<=1.0)
        {
            spO2 = (- 25 * RsIR) + 110;
        }

        if (RsIR>= 1.0 && RsIR<=3.5)
        {
            spO2= (- 35 * RsIR) + 120;
        }

        /* Re-init values */ 
        data->maxi_acir = 0; 
        data->maxi_acr = 0; 
        data->min_acir = 0; 
        data->min_acr = 0; 

        myOxy.spo2 = spO2;
    }   

    /* Return last signal for the next round and return the struct with result */
    data->dernier_signal = myAbsorp.acr;
    
    return myOxy;
        
}
