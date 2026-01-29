#ifndef RAL_H_INCLUDED
#define RAL_H_INCLUDED
#define MRAL 358

Vehiculo ral[MRAL];
int cant=0,contEe=0,maxEe=0,contEf=0,maxEf=0;

void inicializarRAL(){
    int i;
    strcpy(ral[0].patente,"0");
    for(i=0; i<=MRAL; i++){
        strcpy(ral[i].patente,"-1"); //virgen
    }
}

int hashingRAL(char *x, int m){
    int longitud, i, contador=0;
    longitud = strlen(x);
    for(i=0; i<longitud; i++){
        contador = contador + ((int)x[i]) * (i+1);
    }
    return (contador%m);
}

void localizarRAL(Vehiculo v, int *pertenece, int *pos, int posu, int *codigoOperador){

    int i,cont=0, usada,auxE=0,auxME=0,auxMF=0;

    strupr(v.patente);
    i = hashingRAL(v.patente, MRAL);
    usada = 1;

    while(cont<MRAL  && stricmp(ral[i].patente,"-1")!=0 && stricmp(ral[i].patente,v.patente)!=0){
        cont = cont + 1;
        if(stricmp(ral[i].patente,"0")==0 && usada==1){
            posu=i;
            usada = 0;
        }
        i = ((i+1)%MRAL);

        if(*codigoOperador==3){
                auxE=auxE+1;
        }
    }

    if(cont<MRAL && stricmp(ral[i].patente,"-1")!=0){
        *pos=i;
        *pertenece=1;
    }else{
        if(stricmp(ral[posu].patente,"0")==0){
            if(usada==0)
            *pos=posu;
            *pertenece=0;
        }else if(cont<MRAL && stricmp(ral[i].patente,"-1")==0){
            *pos=i;
            *pertenece=0;
        }
    }

    if(*codigoOperador==3){
        if(cont<MRAL)auxE++;
        if(*pertenece){
            contEe=auxE;
            auxME=contEe;
            maxEe=auxME;
        }else{
            contEf=auxE;
            auxMF=contEf;
            maxEf=auxMF;
        }
    }

}

void altaRAL(Vehiculo v, int *exitoA){
    int pertenece,pos=0, posu=-1, codigoOperador=0;
     if(cant==MRAL){
        *exitoA=2;
    }else{

        localizarRAL(v,&pertenece,&pos, posu,&codigoOperador);

        printf("patente alta: %s", v.patente);
        if(!pertenece){
            if(stricmp(ral[pos].patente,"0")==0 || stricmp(ral[pos].patente,"-1")==0){
                ral[pos]=v;
                cant=cant+1;
                *exitoA = 1;
            }else *exitoA=2;
        }else *exitoA = 0;
    }
}

void bajaRAL(Vehiculo v, int *exitoB, int *opp){
    int pertenece,pos,op, posu=0, codigoOperador=0;

    localizarRAL(v,&pertenece,&pos, posu, &codigoOperador);

    if(pertenece){
        if(*opp==1){
                imprimirDatos(ral[pos]);
                printf("\n\n\tConfirmaci%cn de baja -\t[1]SI [2]NO \n\t%cOPCION: ",162,175);
                scanf("%d", &op);
        }
            if(stricmp(ral[pos].patente,v.patente)==0 &&
            stricmp(ral[pos].marcaymodelo,v.marcaymodelo)==0 &&
            ral[pos].anio==v.anio &&
            stricmp(ral[pos].duenio,v.duenio)==0 &&
            stricmp(ral[pos].telefono,v.telefono)==0 &&
            stricmp(ral[pos].servicio,v.servicio)==0 &&
            ral[pos].importe== v.importe &&
            stricmp(ral[pos].fecha,v.fecha)==0){
                op=1;
           }
        if(op==1){
            strcpy(ral[pos].patente,"0");
            *exitoB=2; //lo quiere dar de baja
            cant=cant-1;
        } else *exitoB=3;// no lo da de baja
    }else *exitoB=0; //no lo encontró


}

Vehiculo EvocarRAL(Vehiculo v, int *exitoE,float *cEral, float *cFral, int *codigoOperador,int *costoEMaxRal, int *costoFMaxRal){
    int pertenece=0, pos=0,posu=-1;
    Vehiculo aux;
    localizarRAL(v,&pertenece,&pos,posu, codigoOperador);
    if(pertenece){
        aux= ral[pos];
        if(maxEe>*costoEMaxRal){
            *costoEMaxRal=maxEe;
        }
        *cEral=*cEral+contEe;
        *exitoE=1; //lo encontro
    }else{
        *exitoE=0;
           if(maxEf>*costoFMaxRal){
            *costoFMaxRal=maxEf;
        }
        *cFral=*cFral+contEf;
    }
        return aux;

}

void limpiarEstructuraRAL(){
     contEe=0;
     maxEe=0;
     contEf=0;
     maxEf=0;
}

#endif // RAL_H_INCLUDED
