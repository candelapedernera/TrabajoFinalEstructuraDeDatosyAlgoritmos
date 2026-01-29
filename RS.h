#ifndef RS_H_INCLUDED
#define RS_H_INCLUDED
#define MRS 157
#include "vehiculo.h"

struct Balde{
    Vehiculo v;
    struct Balde *next;
};
typedef struct Balde balde;

typedef struct{
    balde *cur;
    balde *ant;
}auxiliar;

balde *rs[MRS];
int cantidadRS=0,contEers=0,maxEers=0,contEfrs=0,maxEfrs=0;

void inicializarRS(){
    int i;
    for(i=0; i<MRS; i++){
        rs[i]=NULL;
    }
}

int hashingRS(char *x, int m){
    int longitud, i, contador=0;
    longitud=strlen(x);
    for(i=0; i<longitud; i++){
        contador = contador + ((int)x[i]) * (i+1);
    }
    return (contador%m);
}


void localizarRS(Vehiculo v, balde *b, auxiliar *aux, int *pertenece, int *i,int *codigoOperador){

    int auxE=0,j,auxME=0,auxMF=0,longitud=0,contador=0;
    strupr(v.patente);
    *i = hashingRS(v.patente, MRS);
    (*aux).ant=rs[*i];
    (*aux).cur=rs[*i];
    longitud = strlen(v.patente);
    for(j=0; j<longitud; j++){
        contador = contador - ((int)v.patente[j]) * (j+1);
    }
    while((*aux).cur!=NULL && stricmp((*(*aux).cur).v.patente ,v.patente)!=0){
        (*aux).ant = (*aux).cur;
        (*aux).cur = (*aux).cur->next;

        if(*codigoOperador==3){
                auxE=auxE+1;
        }
    }

    if((*aux).cur !=NULL){
        *pertenece = 1;
    }else *pertenece= 0;

    if(*codigoOperador==3){
         if(*pertenece){
            contEers=auxE+1;
            auxME=contEers;
            maxEers=auxME;
        }else{
            contEfrs=auxE;
            auxMF=contEfrs;
            maxEfrs=auxMF;
        }
    }
}

void altaRS(Vehiculo v, balde *b, auxiliar *aux, int *exitoA){
    int pertenece=0, i=0, codigoOperador=0;

    localizarRS(v, b, aux, &pertenece , &i,&codigoOperador);

        if(!pertenece){

            balde *nuevo;
            nuevo= (balde *)malloc(sizeof(balde));
            (*nuevo).v=v;
            (*nuevo).next=NULL;

            if(nuevo!=NULL){
                (*nuevo).next = rs[i];
                rs[i]=nuevo;
                cantidadRS = cantidadRS + 1;
                *exitoA=1;
            }else *exitoA=2; //No tiene mas memoria

        }else *exitoA=0; //ya pertenece el vehiculo.

}

void bajaRS(Vehiculo v, auxiliar *aux, balde *b, int *exitoB, int *opp){
    int pertenece,i=0, op=0,codigoOperador=0;

    localizarRS(v, b, aux, &pertenece , &i,&codigoOperador);

    if(pertenece){
         if(*opp==1){
                imprimirDatos((*aux).cur->v);
                printf("\n\n\tConfirmaci%cn de baja -\t[1]SI [2]NO \n\t%cOPCION: ",162,175);
                scanf("%d", &op);
        }
            if(stricmp((*(*aux).cur).v.patente,v.patente)==0 &&
            stricmp((*(*aux).cur).v.marcaymodelo,v.marcaymodelo)==0 &&
            (*(*aux).cur).v.anio==v.anio &&
            stricmp((*(*aux).cur).v.duenio,v.duenio)==0 &&
            stricmp((*(*aux).cur).v.telefono,v.telefono)==0 &&
            stricmp((*(*aux).cur).v.servicio,v.servicio)==0 &&
            (*(*aux).cur).v.importe== v.importe &&
            stricmp((*(*aux).cur).v.fecha,v.fecha)==0){
                op=1;
           }
        if(op==1){
            if(stricmp((*(*aux).ant).v.patente,v.patente)==0){
                rs[i]= (*aux).cur->next;
            }else (*aux).ant->next=(*aux).cur->next;
            free((*aux).cur);
            *exitoB=2;
        }else *exitoB=3;// no lo da de baja

    }else *exitoB=0; //no lo encontró
}

void imprimirRS(balde *b, auxiliar *aux){
    int i;

    for(i=0; i<MRS; i++){
            printf("\n\nPOS-> %d",i);
            b=rs[i];
        if(b==NULL)
            printf("\n\tNULL\n");
        else{
            while(b!=NULL){
                imprimirDatos((*b).v);
                printf("\n");
                (b)= (*b).next;
            }
        }
    }
}

Vehiculo EvocarRS(Vehiculo v, balde *b, auxiliar *aux, int *exitoE,float *cErs, float *cFrs, int *codigoOperador,int *costoEMaxRs, int *costoFMaxRs){
    int i, pertenece;
    localizarRS(v, b, aux, &pertenece , &i,codigoOperador);
    Vehiculo auxvehi;

    if(pertenece){
        auxvehi = (*aux).cur->v;
        if(maxEers>*costoEMaxRs){
            *costoEMaxRs=maxEers;
        }
        *cErs=*cErs+contEers;
        *exitoE=1;
    }else{
        if(maxEfrs>*costoFMaxRs){
            *costoFMaxRs=maxEfrs;
        }
        *cFrs=*cFrs+contEfrs;
        *exitoE=0;
    }

    return auxvehi;
}

void limpiarEstructuraRS(balde *b,auxiliar *aux){
    int i=0;
    for(i=0; i<MRS; i++){
        b=rs[i];
         while(b!=NULL){
            (*aux).cur=b;
            (b)= (*b).next;
            free((*aux).cur);
        }
    }
    for(i=0; i<MRS; i++){
        rs[i]=NULL;
    }
    contEers=0;
    maxEers=0;
    contEfrs=0;
    maxEfrs=0;
}

#endif // RS_H_INCLUDED
