#include <stdio.h>
#include <stdlib.h>
#include "iir.h"
#include "fir.h"
#include "fichiers.h"
#include "affichage.h"
#include "mesure.h"
#include "define.h"
#include "integration.h"

int main()
{
    integrationTest("record1.dat");
    return EXIT_SUCCESS; 
}
