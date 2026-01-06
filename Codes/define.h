#ifndef DEFINE_H
#define DEFINE_H

#include <unistd.h>
#include <stdbool.h>

/*! ------------------------------------------------------------
  
  \struct absorp
 
  \brief measures
  
  ------------------------------------------------------------*/

typedef struct{
		float acr;  /*!< AC R */
		float dcr;  /*!< DC R */
		float acir;  /*!< AC IR */
		float dcir;  /*!< DC IR */
	} absorp;

/*! ------------------------------------------------------------
  
  \struct oxy
 
  \brief   
  
  ------------------------------------------------------------*/

typedef struct{
		int spo2;  /*!< SPO2 */
		int pouls;  /*!< Pouls */
	} oxy;

/*! ------------------------------------------------------------
  
  \struct fir_data
 
  \brief data storage  
  
  ------------------------------------------------------------*/

typedef struct{
	float* xAcr;
	float* xAcir; 
}fir_data; 

/*! ------------------------------------------------------------
  
  \struct iir_data
 
  \brief data storage 
  
  ------------------------------------------------------------*/

typedef struct{
	float Previous_xAcr;
  float Previous_xAcir; 
}iir_data; 

/*! ------------------------------------------------------------
  
  \struct iir_data
 
  \brief data storage 
  
  ------------------------------------------------------------*/

typedef struct{
	float maxi_acr;
  float min_acr;
  float maxi_acir;
  float min_acir;
  float periode;
  float count;
  float nouvelle_val;
  float dernier_signal;
  int nb_passage_zero;
  bool Status; 
  float* index_period; 
}mesure_data; 


#endif // DEFINE_H
