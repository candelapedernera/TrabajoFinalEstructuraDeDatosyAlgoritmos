#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "RS.h"
#include "RAC.h"
#include "RAL.h"
#include "vehiculo.h"

#define aa 160
#define e 130
#define ii 161
#define o 162
#define O 224
#define u 163
#define n 164
#define nn 165

void encabezado();
void ingreso_vehiculo(Vehiculo, int *, int*, int*,int, balde *, auxiliar *);
void baja_vehiculo(Vehiculo , int*, int*, int*,int ,int *, balde *, auxiliar *);
void Lectura_operaciones(Vehiculo , int *, int *,int*, int *,balde *, auxiliar *);

/*
    Costos alcanzados con el archivo Operaciones.txt

        COSTOS                  RAL             RAC              RS
        _____________________________________________________________________________

        MAX. EVOC. EX.          3.00            3.00            3.00

        MED. EVOC. EX.          1.09            1.09            1.15

        MAX. EVOC. NO EX.       4.00            5.00            1.00

        MED. EVOC. NO EX.       2.58            2.42            0.15


    ANALISIS
    -----RAC y RAL------

    Como se puede observar en ambas listas sus costos son muy parecidos, el peor caso para ambas es la evocación
    máxima de un elemento que fracasa.

    ---------RS---------
    Comparando el Rebalse Separado con el Rebalse Abierto Lienal y el Rebalse Abierto Cudrático
    sus costos son inferiores, el RS actua como una lista vinculada desordenada mientras que las otras dos
    (RAL y RAC) trabajan como listas secuenciales desordenadas. Por lo visto en prácticos anteriores trabajar con
    punteros es menos costoso a la hora de localizar si elegimos la función de costo adecuada.

    CONCLUSION
    Debido a los datos obtenidos elegiríamos el Rebalse Separado para trabajar ya que se distribuyen los datos por
    medio de un hashing y luego se utiliza la técnica de la LVO desordenada. Sin embargo los 3 costos dieron resultados
    muy similares.

*/

int main()
{
    Vehiculo v;
    balde b;
    auxiliar auxi;
    inicializarRS();
    inicializarRAC();
    inicializarRAL();
    int i = 0, elemrs = 0, elemrac=0, elemral=0,op = 0, op1 = 0, exito = 0, opp = 0;
    int codigoOperador=0, costoEMaxRal=0, costoFMaxRal=0,costoEMaxRs=0,costoFMaxRs=0,costoEMaxRac=0,costoFMaxRac=0;
    float cEral=0, cFral=0,cErs=0,cFrs=0,cErac=0,cFrac=0;

    do
    {
        system("cls");
        encabezado();
        printf("\n\tOPCIONES: \n\n");
        printf("\n\t[1]Administrar Estructuras\n\n\t[2]Comparar Estructuras\n\n\t[3]Salir");
        printf("\n\n\t%cOPCION: ", 175);
        scanf("%d", &opp);
        while (opp > 3 || opp < 1)
        {
            printf("\n\tOPCI%cN INCORRECTA", O);
            Sleep(1000);
            system("cls");
            encabezado();
            system("cls");
            encabezado();
            printf("\n\tOPCIONES: \n\n");
            printf("\n\t[1]Administrar Estructuras\n\n\t[2]Comparar Estructuras\n\n\t[3]Salir");
            printf("\n\n\t%cOPCION: ", 175);
            scanf("%d", &opp);
        }
        system("cls");
        switch (opp)
        {
        case 1:
        {
            do
            {
                system("cls");
                encabezado();
                printf("\n\tAcceder a datos por medio de: \n\n");
                printf("\n\t[1]Rebalse Separado(RS)\n\n\t[2]Rebalse Abierto Cuadr%ctico(RAC)\n\n\t[3]Rebalse Abierto Lineal(RAL).\n\n\t[4]Men%c anterior",aa,u);
                printf("\n\n\t%cOPCION: ", 175);
                scanf("%d", &op);
                while (op > 4 || op < 1)
                {
                    printf("\n\tOPCI%cN INCORRECTA", O);
                    Sleep(1000);
                    system("cls");
                    encabezado();
                    system("cls");
                    encabezado();
                    printf("\n\tAcceder a datos por medio de: \n\n");
                    printf("\n\t[1]Rebalse Separado(RS)\n\n\t[2]Rebalse Abierto Cuadr%ctico(RAC)\n\n\t[3]Rebalse Abierto Lineal(RAL).\n\n\t[4]Men%c anterior",aa,u);
                    printf("\n\n\t%cOPCION: ", 175);
                    scanf("%d", &op);
                }
                system("cls");
                switch (op)
                {
                case 1:
                { // RS
                    do
                    {
                        encabezado();
                        printf("\n\tRS\n ");
                        printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal", ii, ii,aa, u);
                        printf("\n\n\t%cOPCION: ", 175);
                        scanf("%d", &op1);
                        while (op1 > 7 || op1 < 1)
                        {
                            printf("\n\tOPCI%cN INCORRECTA", O);
                            Sleep(1000);
                            system("cls");
                            encabezado();
                            printf("\n\tRS\n ");
                            printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal", ii, ii,aa, u);
                            printf("\n\n\t%cOPCION: ", 175);
                            scanf("%d", &op1);
                        }
                        switch (op1){
                            case 1:
                            {
                                system("cls");
                                encabezado();
                                if(elemrs<MRS){
                                ingreso_vehiculo(v, &elemrs, &elemrac,&elemral, op, &b,&auxi);
                                }else printf("\n\n\tNo tiene m%cs memoria \n\n",aa);
                                printf("\n\t");
                                system("pause");
                                system("cls");
                            }
                            break;
                            case 2:
                            {
                                system("cls");
                                encabezado();
                                if (elemrs == 0)
                                {
                                    printf("\n\tNo se puede realizar la baja. Lista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                                else
                                {
                                    baja_vehiculo(v, &elemrs,&elemrac,&elemral, op, &opp, &b,&auxi);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 3:
                            {
                                system("cls");
                                encabezado();
                                if (elemrs == 0)
                                {
                                    printf("\n\tNo hay veh%cculos registrados. Lista vacia\n", ii);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                                else
                                {
                                    printf("\n\tIngrese la Patente del veh%cculo a consultar el servicio: ", ii);
                                    scanf(" %[^\n]s", v.patente);
                                    while (strlen(v.patente) > 7)
                                    {
                                        printf("\n\tError de ingreso.\n\n\tPatente: ");
                                        scanf(" %[^\n]s", v.patente);
                                    }
                                    Vehiculo aux= EvocarRS(v,&b,&auxi,&exito,&cErs,&cFrs,&codigoOperador,&costoEMaxRs,&costoFMaxRs);

                                    if (exito == 0){
                                        printf("\n\tEl auto con patente %s no se encuentra registrado. No se ha realizado servicio mec%cnico.", v.patente, aa);
                                    }else{
                                        printf("\n\t Al auto con patente %s se le ha realizado el servicio: %s", aux.patente,aux.servicio);
                                        printf("\n\n\t");
                                        imprimirDatos(aux);
                                    }
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 4:
                            {
                                system("cls");
                                encabezado();
                                if (elemrs == 0)
                                {
                                    printf("\n\tLista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                                else
                                {
                                    imprimirRS(&b,&auxi);
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                        }
                    } while (op1 != 5);
                }
                break;
                case 2:{
                    do{
                        encabezado();
                        printf("\n\tRAC\n ");
                        printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal",  ii, ii,aa, u);
                        printf("\n\n\t%cOPCION: ", 175);
                        scanf("%d", &op1);
                        while (op1 > 7 || op1 < 1)
                        {
                            printf("\n\tOPCI%cN INCORRECTA", O);
                            Sleep(1000);
                            system("cls");
                            encabezado();
                            printf("\n\tRAC\n ");
                            printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal", ii, ii,aa, u);
                            printf("\n\n\t%cOPCION: ", 175);
                            scanf("%d", &op1);
                        }
                        switch (op1){
                            case 1:
                            {
                                system("cls");
                                encabezado();
                                if(elemrac<MRAC){
                                ingreso_vehiculo(v, &elemrs, &elemrac,&elemral,op, &b,&auxi);
                                }else printf("\n\n\tNo se puede ingresar mas vehiculo \n\n");
                                printf("\n\t");
                                system("pause");
                                system("cls");
                            }
                            break;
                            case 2:
                            {
                                system("cls");
                                encabezado();
                                if (elemrac == 0){
                                    printf("\n\tNo se puede realizar la baja. Lista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    baja_vehiculo(v, &elemrs, &elemrac,&elemral,op, &opp, &b,&auxi);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 3:
                            {
                                system("cls");
                                encabezado();
                                if (elemrac == 0){
                                    printf("\n\tNo hay veh%cculos registrados. Lista vacia\n", ii);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    printf("\n\tIngrese la Patente del veh%cculo a consultar el servicio: ", ii);
                                    scanf(" %[^\n]s", v.patente);
                                    while (strlen(v.patente) > 7)
                                    {
                                        printf("\n\tError de ingreso.\n\n\tPatente: ");
                                        scanf(" %[^\n]s", v.patente);
                                    }
                                    Vehiculo aux= EvocarRAC(v,&exito,&cErac,&cFrac,&codigoOperador,&costoEMaxRac,&costoFMaxRac);

                                    if (exito == 0){
                                        printf("\n\tEl auto con patente %s no se encuentra registrado. No se ha realizado servicio mec%cnico.", v.patente, aa);
                                    }else{
                                        printf("\n\t Al auto con patente %s se le ha realizado el servicio: %s", aux.patente,aux.servicio);
                                        printf("\n\n\t");
                                        imprimirDatos(aux);
                                    }
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 4:
                            {
                                system("cls");
                                encabezado();

                                if (elemrac == 0){
                                    printf("\n\tLista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    for(i=0;i<MRAC;i++){
                                        printf("\n\nPosici%cn %d \n",o, i);
                                        imprimirDatosRA(rac[i]);
                                    }
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                        }
                    } while (op1 != 5);
                }break;
                case 3:{
                    do{
                        encabezado();
                        printf("\n\tRAL\n ");
                        printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal",  ii, ii,aa, u);
                        printf("\n\n\t%cOPCION: ", 175);
                        scanf("%d", &op1);
                        while (op1 > 7 || op1 < 1)
                        {
                            printf("\n\tOPCI%cN INCORRECTA", O);
                            Sleep(1000);
                            system("cls");
                            encabezado();
                            printf("\n\tRAL\n ");
                            printf("\n\t[1]Ingresar nuevo veh%cculo \n\n\t[2]Eliminar veh%cculo \n\n\t[3]Consultar sobre servicio mec%cnico\n\n\t[4]Mostrar estructura\n\n\t[5]Volver al men%c principal", ii, ii,aa, u);
                            printf("\n\n\t%cOPCION: ", 175);
                            scanf("%d", &op1);
                        }
                        switch (op1){
                            case 1:
                            {
                                system("cls");
                                encabezado();
                                if(elemral<MRAL){
                                ingreso_vehiculo(v, &elemrs, &elemrac,&elemral,op, &b,&auxi);
                                }else printf("\n\n\tNo se puede ingresar mas vehiculo \n\n");
                                printf("\n\t");
                                system("pause");
                                system("cls");
                            }
                            break;
                            case 2:
                            {
                                system("cls");
                                encabezado();
                                if (elemral == 0){
                                    printf("\n\tNo se puede realizar la baja. Lista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    baja_vehiculo(v, &elemrs, &elemrac,&elemral,op, &opp, &b,&auxi);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 3:
                            {
                                system("cls");
                                encabezado();
                                if (elemral == 0){
                                    printf("\n\tNo hay veh%cculos registrados. Lista vacia\n", ii);
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    printf("\n\tIngrese la Patente del veh%cculo a consultar el servicio: ", ii);
                                    scanf(" %[^\n]s", v.patente);
                                    while (strlen(v.patente) > 7)
                                    {
                                        printf("\n\tError de ingreso.\n\n\tPatente: ");
                                        scanf(" %[^\n]s", v.patente);
                                    }
                                    Vehiculo aux= EvocarRAL(v,&exito,&cEral,&cFral,&codigoOperador,&costoEMaxRal,&costoFMaxRal);

                                    if (exito == 0){
                                        printf("\n\tEl auto con patente %s no se encuentra registrado. No se ha realizado servicio mec%cnico.", v.patente, aa);
                                    }else{
                                        printf("\n\t Al auto con patente %s se le ha realizado el servicio: %s", aux.patente,aux.servicio);
                                        printf("\n\n\t");
                                        imprimirDatos(aux);
                                    }
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                            case 4:
                            {
                                system("cls");
                                encabezado();

                                if (elemral == 0){
                                    printf("\n\tLista vacia\n");
                                    printf("\n\t");
                                    system("pause");
                                    system("cls");
                                }else{
                                    for(i=0;i<MRAL;i++){
                                        printf("\n\nPosici%cn %d \n",o, i);
                                        imprimirDatosRA(ral[i]);
                                    }
                                    printf("\n\n\t");
                                    system("pause");
                                    system("cls");
                                }
                            }
                            break;
                        }
                    } while (op1 != 5);
                }break;
            }
            }while (op != 4);
        }break;
        case 2:
            {
                system("cls");
                encabezado();
                Lectura_operaciones(v, &opp, &elemrs, &elemrac,&elemral,&b,&auxi);
                printf("\n\n\t");
                system("pause");
                system("cls");
        }break;
        case 3:
            {
                system("cls");
                encabezado();
                printf("\n\t Gracias por utiizar nuestro servicio \n\n\t\t  -EL BOLIDO-\n\n\t");
                printf("\n\n\t");
                system("pause");
                system("cls");
        }break;
            }
        } while (opp != 3);
    return 0;
}
void encabezado()
{

    printf("\n\t\t\t\t\t    EL BOLIDO \n\n"
           "\t\t\t     Servicio Mec%cnico de la consecionaria \n"
           "\t___________________________________________________________________________\n\n",
           aa);
}

void ingreso_vehiculo(Vehiculo v, int *elemrs, int *elemrac, int *elemral, int op, balde *b, auxiliar *auxi)
{

    int exito;

    printf("\n\tINGRESO DE VEH%cCULO \n\n\tDatos a completar\n ", 214);

    printf("\n\tPatente: ");
    scanf(" %[^\n]s", v.patente);
    while (strlen(v.patente) > 7)
    {
        printf("\n\tError de ingreso.\n\n\tPatente: ");
        scanf(" %[^\n]s", v.patente);
    }

    printf("\n\tMarca y Modelo: ");
    scanf(" %[^\n]s", v.marcaymodelo);
    while (strlen(v.marcaymodelo) > 60)
    {
        printf("\n\tError de ingreso.\n\n\tMarca y Modelo: ");
        scanf(" %[^\n]s", v.marcaymodelo);
    }

    printf("\n\tA%cO: ", nn);
    scanf("%d", &v.anio);
    while (v.anio <= 1700 || v.anio > 2024)
    {
        printf("\n\tError de ingreso.\n\n\tA%cO: ", nn);
        scanf("%d", &v.anio);
    }

    printf("\n\tDue%co: ", n);
    scanf(" %[^\n]s", v.duenio);
    while (strlen(v.duenio) > 50)
    {
        printf("\n\tError de ingreso.\n\n\tDue%co: ", n);
        scanf(" %[^\n]s", v.duenio);
    }

    printf("\n\tTel%cfono: ", e);
    scanf(" %[^\n]s", v.telefono);
    while (strlen(v.telefono) > 15)
    {
        printf("\n\tError de ingreso.\n\n\tTel%cfono: ", e);
        scanf(" %[^\n]s", v.telefono);
    }

    printf("\n\tServicio: ");
    scanf(" %[^\n]s", v.servicio);
    while (strlen(v.servicio) > 70)
    {
        printf("\n\tError de ingreso.\n\n\tServicio: ");
        scanf(" %[^\n]s", v.servicio);
    }

    printf("\n\tImporte: ");
    scanf("%f", &v.importe);
    while (v.importe < 0)
    {
        printf("\n\tError de ingreso.\n\n\tImporte: ");
        scanf("%f", &v.importe);
    }

    printf("\n\tFecha: ");
    scanf(" %[^\n]s", v.fecha);
    while (strlen(v.fecha) > 10)
    {
        printf("\n\tError de ingreso.\n\n\tFecha: ");
        scanf(" %[^\n]s", v.fecha);
    }

    switch (op)
    {
    case 1:
    {
        altaRS(v,b,auxi, &exito);
        if (exito == 1){
            printf("\n\tVeh%cculo ingresado correctamente\n\t--------------------------------\n\n", ii);
            *elemrs = *elemrs + 1;
            printf("\n elem-> %d", *elemrs);
        }else if(exito==0){
            printf("\n\tEl veh%cculo ingresado ya se encuentra registrado\n\t-------------------------------------------------\n\n", ii);
        }else printf("\n\tNo tiene mas memoria para un nuevo vehiculo\n\t");
    }
    break;
    case 2:
    {
       altaRAC(v, &exito);
        if (exito == 1){
            printf("\n\tVeh%cculo ingresado correctamente\n\t--------------------------------\n\n", ii);
            *elemrac = *elemrac + 1;
        }else if(exito==2){
            printf("\n\tNo consigue lugar para un nuevo vehiculo\n\t");
        }else printf("\n\tEl veh%cculo ingresado ya se encuentra registrado\n\t-------------------------------------------------\n\n", ii);
    }
    break;
    case 3:
    {
        altaRAL(v, &exito);
         if(exito==1){
             printf("\n\tVeh%cculo ingresado correctamente\n\t--------------------------------\n\n",ii);
             *elemral=*elemral+1;
         }else if(exito==2){
              printf("\n\tNo consigue lugar para un nuevo vehiculo\n\t");
         }else printf("\n\tEl veh%cculo ingresado ya se encuentra registrado\n\t-------------------------------------------------\n\n",ii);

    }break;
    }
}

void baja_vehiculo(Vehiculo v, int *elemrs, int *elemrac, int *elemral, int op, int *opp, balde *b, auxiliar *auxi)
{
    int exito;

    printf("\tIngrese la Patente del veh%cculo que desea eliminar: ", ii);
    scanf(" %[^\n]s", v.patente);
    while (strlen(v.patente) > 7)
    {
        printf("\n\tError de ingreso.\n\n\tPatente: ");
        scanf(" %[^\n]s", v.patente);
    }
    switch (op)
    {
    case 1:
    { // RS
        bajaRS(v,auxi,b, &exito, opp);

        switch (exito)
        {
        case 0:
            printf("\n\tNo se encontro el veh%cculo\n", ii);
            break;
        case 2:
            printf("\n\tSe dio de baja con exito\n");
            *elemrs = *elemrs - 1;
            break;
        case 3:
            printf("\n\tNo se dio de baja\n");
            break;
        }
    }
    break;
    case 2:
    { // RAC
        bajaRAC(v, &exito, opp);
        switch (exito)
        {
        case 0:
            printf("\n\tNo se encontro el veh%cculo\n", ii);
            break;
        case 2:
            printf("\n\tSe dio de baja con exito\n");
            *elemrac = *elemrac - 1;
            break;
        case 3:
            printf("\n\tNo se dio de baja\n");
            break;
        }
    }
    break;
    case 3:
    { // RAL
           bajaRAL(v,&exito,opp);

           switch(exito){
               case 0: printf("\n\tNo se encontro el veh%cculo\n",ii);break;
               case 2: printf("\n\tSe dio de baja con exito\n");
                       *elemral= *elemral-1;
                       break;
               case 3: printf("\n\tNo se dio de baja\n");break;
           }

    }
    break;
    }
}
void Lectura_operaciones(Vehiculo v, int *opp, int *elemrs, int *elemrac, int *elemral,balde *b, auxiliar *auxi)
{
     // REINICIAR ESTRUCTURAS
    limpiarEstructuraRAC();
    limpiarEstructuraRAL();
    limpiarEstructuraRS(b,auxi);
    //VARIABLES
    int codigoOperador, exitoA = 0, exitoB = 0, exitoErs = 0, exitoErac=0, exitoEral=0;
    int evocErs = 0, evocErac=0, evocFrs = 0,evocFrac=0, evocEral=0, evocFral=0;
    float maxEvocarEral=0,maxEvocarFral=0;
    float maxEvocarErs=0,maxEvocarFrs=0;
    float maxEvocarErac=0,maxEvocarFrac=0;
    float medioEvocarEral=0,medioEvocarFral=0;
    float medioEvocarErs=0,medioEvocarFrs=0;
    float medioEvocarErac=0,medioEvocarFrac=0;
    float cEral=0,cFral=0,cErs=0,cFrs=0,cErac=0,cFrac=0;
    int costoEMaxRal=0,costoFMaxRal=0,costoEMaxRs=0,costoFMaxRs=0,costoEMaxRac=0,costoFMaxRac=0;
    *elemrac=0;
    *elemral=0;
    *elemrs=0;

    FILE *fp;
    if ((fp = fopen("Operaciones.txt", "r")) == NULL)
    {
        printf("\n\tNo se puede abrir el archivo.");
    }
    else
    {
        while ((feof(fp)) == 0)
        {
            fscanf(fp, "%d", &codigoOperador);

            if (codigoOperador == 1 || codigoOperador == 2)
            {
                fscanf(fp, " %[^\n]", v.patente);
                fscanf(fp, " %[^\n]", v.marcaymodelo);
                fscanf(fp, "%d", &v.anio);
                fscanf(fp, " %[^\n]", v.duenio);
                fscanf(fp, " %[^\n]", v.telefono);
                fscanf(fp, " %[^\n]", v.servicio);
                fscanf(fp, "%f", &v.importe);
                fscanf(fp, " %[^\n]", v.fecha);
                switch (codigoOperador)
                {
                case 1:
                { // alta de todos :)
                    // alta RS

                    altaRS(v, b,auxi,&exitoA);
                    if (exitoA == 0){
                        *elemrs = *elemrs + 1;
                    }
                    // alta RAC
                    if (*elemrac < MRAC){
                        altaRAC(v, &exitoA);
                        if (exitoA == 1){
                            *elemrac = *elemrac + 1;
                        }
                    }
                     // alta RAL
                    if (*elemral < MRAL){
                        altaRAL(v, &exitoA);
                        if (exitoA == 1){
                            *elemral = *elemral + 1;
                        }
                    }
                }
                break;
                case 2:
                { // baja de todos :)
                    // Baja RS
                    bajaRS(v,auxi, b, &exitoB, opp);
                    if (exitoB == 2){
                        *elemrs = *elemrs - 1;
                    }
                    exitoB = 0;
                    //Baja RAC
                    bajaRAC(v, &exitoB,opp);
                    if (exitoB == 2){
                        *elemrac = *elemrac - 1;
                    }
                    exitoB = 0;
                    //Baja RAL
                    bajaRAL(v,&exitoB,opp);
                    if (exitoB == 2)
                    {
                        *elemral = *elemral - 1;
                    }
                    exitoB = 0;

                }break;
                }
            }
            else if (codigoOperador == 3)
            {
                fscanf(fp, " %[^\n]", v.patente);
                // evocar de todos :)
                // evocar RS
                EvocarRS(v,b,auxi, &exitoErs,&cErs,&cFrs,&codigoOperador,&costoEMaxRs,&costoFMaxRs);
                if (exitoErs == 1){
                    evocErs = evocErs + 1;
                }else evocFrs = evocFrs + 1;
                // evocar RAC
                EvocarRAC(v, &exitoErac, &cErac,&cFrac,&codigoOperador,&costoEMaxRac,&costoFMaxRac);
                if (exitoErac == 1){
                    evocErac = evocErac + 1;
                }else evocFrac = evocFrac + 1;
                // evocar RAL
                EvocarRAL(v,&exitoEral,&cEral,&cFral,&codigoOperador,&costoEMaxRal,&costoFMaxRal);
                if (exitoEral == 1){
                    evocEral = evocEral + 1;
                }else evocFral = evocFral + 1;
            }
            else
            {
                printf("\n\tError.C%cdigo de operaci%cn no reconocido.", o, o);
            }
        }
    }
    fclose(fp);


    //costos RAL
    maxEvocarEral = costoEMaxRal;
    if(cEral!=0 && evocEral!=0)
        medioEvocarEral = cEral/evocEral;
    else medioEvocarEral=0;
    maxEvocarFral = costoFMaxRal;
    if(cFral!=0 && evocFral!=0)
        medioEvocarFral = cFral/evocFral;
    else medioEvocarFral=0;

    //costos RS
    maxEvocarErs = costoEMaxRs;
    if(cErs!=0 && evocErs!=0)
        medioEvocarErs = cErs/evocErs;
    else medioEvocarErs=0;
    maxEvocarFrs = costoFMaxRs;
    if(cFrs!=0 && evocFrs!=0)
        medioEvocarFrs = cFrs/evocFrs;
    else medioEvocarFrs=0;

    //costos RAC
    maxEvocarErac = costoEMaxRac;
    if(cErac!=0 && evocErac!=0)
        medioEvocarErac = cErac/evocErac;
    else medioEvocarErac=0;
    maxEvocarFrac = costoFMaxRac;
    if(cFrac!=0 && evocFrac!=0)
        medioEvocarFrac = cFrac/evocFrac;
    else medioEvocarFrac=0;



    printf("\n\n\tCOSTOS \t\t\tRAL\t\tRAC\t\tRS\n");
    printf("\t_____________________________________________________________________________\n");
    printf("\n\tMAX. EVOC. EX. \t\t%.2f\t\t%.2f\t\t%.2f\n", maxEvocarEral, maxEvocarErac,maxEvocarErs);
    printf("\n\tMED. EVOC. EX. \t\t%.2f\t\t%.2f\t\t%.2f\n", medioEvocarEral,medioEvocarErac,medioEvocarErs);
    printf("\n\tMAX. EVOC. NO EX. \t%.2f\t\t%.2f\t\t%.2f\n", maxEvocarFral, maxEvocarFrac,maxEvocarFrs);
    printf("\n\tMED. EVOC. NO EX. \t%.2f\t\t%.2f\t\t%.2f\n", medioEvocarFral, medioEvocarFrac, medioEvocarFrs);

}
