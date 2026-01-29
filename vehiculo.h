#ifndef VEHICULO_H_INCLUDED
#define VEHICULO_H_INCLUDED

#define MAXP 8
#define MAXMM 61
#define MAXD 51
#define MAXT 16
#define MAXS 71
#define MAXF 11


typedef struct{
 char patente[MAXP];
 char marcaymodelo[MAXMM];
 int anio;
 char duenio[MAXD];
 char telefono[MAXT];
 char servicio[MAXS];
 float importe;
 char fecha[MAXF];
}Vehiculo;

void imprimirDatos(Vehiculo v){
    printf("\n\tPatente: %s", v.patente);
    printf("\n\tMarca y Modelo: %s", v.marcaymodelo);
    printf("\n\tA%co: %d",164, v.anio);
    printf("\n\tDue%co: %s",164, v.duenio);
    printf("\n\tTel%cfono: %s",130, v.telefono);
    printf("\n\tServicio: %s", v.servicio);
    printf("\n\tImporte: %.2f",v.importe);
    printf("\n\tFecha: %s", v.fecha);
}

void imprimirDatosRA(Vehiculo v){
       if(strcmp(v.patente,"-1")==0){
            printf("\n\t---Celda nunca usada---");
        }else if(strcmp(v.patente,"0")==0){
            printf("\n\t---Celda libre---");
        }else if((strcmp(v.patente,"-1")!=0) && (strcmp(v.patente,"0")!=0)){
            imprimirDatos(v);
            printf("\n\t---Ocupada---");
        }
}

#endif // VEHICULO_H_INCLUDED
