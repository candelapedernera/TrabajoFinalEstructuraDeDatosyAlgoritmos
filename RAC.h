#ifndef RAC_H_INCLUDED
#define RAC_H_INCLUDED
#define MRAC 389

Vehiculo rac[MRAC];
int cantidad =0,contEerac=0,maxEerac=0,contEfrac=0,maxEfrac=0;

void inicializarRAC(){
    int i;
    strcpy(rac[0].patente,"0");
    for(i=0; i<=MRAC; i++){
        strcpy(rac[i].patente,"-1"); //virgen
    }
}

int hashing(char *x, int m){
    int longitud, i, contador=0;
    longitud = strlen(x);
    for(i=0; i<longitud; i++){
        contador = contador + ((int)x[i]) * (i+1);
    }
    return (contador%m);
}

void localizarRAC(Vehiculo v, int *pertenece, int *pos, int posu, int *codigoOperador){

    int i,k,cant=0, usada,auxE=0,auxME=0,auxMF=0;
    strupr(v.patente);
    i = hashing(v.patente, MRAC);
    k = 1;
    usada = 1;

    while(cant<MRAC  && stricmp(rac[i].patente,"-1")!=0 && stricmp(rac[i].patente,v.patente)!=0){
        cant = cant + 1;
        if(stricmp(rac[i].patente,"0")==0 && usada==1){
            posu=i;
            usada = 0;
        }
        i = ((i+k)%MRAC);
        k= k+1;
         if(*codigoOperador==3){
                auxE=auxE+1;
        }
    }
    if(cant<MRAC && stricmp(rac[i].patente,"-1")!=0){
        *pos=i;
        *pertenece=1;
    }else{
        if(stricmp(rac[posu].patente,"0")==0){
            if(usada==0)
            *pos=posu;
            *pertenece=0;
        }else if(cant<MRAC && stricmp(rac[i].patente,"-1")==0){
            *pos=i;
            *pertenece=0;
        }
    }

    if(*codigoOperador==3){
        if(cant<MRAC)auxE++;
        if(*pertenece){
            contEerac=auxE;
            auxME=contEerac;
            maxEerac=auxME;
        }else{
            contEfrac=auxE;
            auxMF=contEfrac;
            maxEfrac=auxMF;
        }
    }
}

void altaRAC(Vehiculo v, int *exitoA){
    int pertenece,pos=0, posu=-1,codigoOperador=0;
     if(cantidad==MRAC){
        *exitoA=2;
    }else{

        localizarRAC(v,&pertenece,&pos, posu,&codigoOperador);

        if(!pertenece){
            if(stricmp(rac[pos].patente,"0")==0 || stricmp(rac[pos].patente,"-1")==0){
                rac[pos]=v;
                cantidad=cantidad+1;
                *exitoA = 1;
            }else *exitoA=2;
        }else *exitoA = 0;
    }
}

void bajaRAC(Vehiculo v, int *exitoB, int *opp){
    int pertenece,pos,op, posu=0,codigoOperador=0;

    localizarRAC(v,&pertenece,&pos, posu,&codigoOperador);

    if(pertenece){
        if(*opp==1){
                imprimirDatos(rac[pos]);
                printf("\n\n\tConfirmaci%cn de baja -\t[1]SI [2]NO \n\t%cOPCION: ",162,175);
                scanf("%d", &op);
        }
            if(stricmp(rac[pos].patente,v.patente)==0 &&
            stricmp(rac[pos].marcaymodelo,v.marcaymodelo)==0 &&
            rac[pos].anio==v.anio &&
            stricmp(rac[pos].duenio,v.duenio)==0 &&
            stricmp(rac[pos].telefono,v.telefono)==0 &&
            stricmp(rac[pos].servicio,v.servicio)==0 &&
            rac[pos].importe== v.importe &&
            stricmp(rac[pos].fecha,v.fecha)==0){
                op=1;
           }
        if(op==1){
            strcpy(rac[pos].patente,"0");
            *exitoB=2; //lo quiere dar de baja
            cantidad=cantidad-1;
        } else *exitoB=3;// no lo da de baja
    }else *exitoB=0; //no lo encontró


}

Vehiculo EvocarRAC(Vehiculo v, int *exitoE,float *cErac, float *cFrac, int *codigoOperador,int *costoEMaxRac, int *costoFMaxRac){ // poner exito
    int pertenece=0, pos=0,posu=-1;
    Vehiculo aux;
    localizarRAC(v,&pertenece,&pos,posu,codigoOperador);
    if(pertenece){
        aux= rac[pos];
         if(maxEerac>*costoEMaxRac){
            *costoEMaxRac=maxEerac;
        }
        *cErac=*cErac+contEerac;
        *exitoE=1; //lo encontro
    }else{

         if(maxEfrac>*costoFMaxRac){
            *costoFMaxRac=maxEfrac;
        }
        *cFrac=*cFrac+contEfrac;
        *exitoE=0;
    }
        return aux;

}
void limpiarEstructuraRAC(){
     contEerac=0;
     maxEerac=0;
     contEfrac=0;
     maxEfrac=0;
}

#endif // RAC_H_INCLUDED
