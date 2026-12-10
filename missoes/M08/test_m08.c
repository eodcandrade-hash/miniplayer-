#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "fila.h"
#include "lse.h"

static int cmp(const void *a,const void *b){
  int x=*(const int*)a,y=*(const int*)b;
  return (x>y)-(x<y);
}

static int liberadas;
static void liberar(void *p){
++liberadas;
free(p);
}

static void fifo(void){
 int a=1,b=2,c=3; 
 t_fila *f=fila_criar(),*g=fila_criar(); 
 assert(f&&g);
 assert(fila_frente(f)==NULL && fila_desenfileirar(f)==NULL);
 assert(fila_enfileirar(f,&a)==1); 
 assert(fila_enfileirar(f,&b)==1);
 assert(fila_enfileirar(g,&c)==1); 
 assert(fila_frente(f)==&a); 
 assert(fila_frente(f)==&a);
 assert(fila_desenfileirar(f)==&a); 
 assert(fila_enfileirar(f,&c)==1);
 assert(fila_desenfileirar(f)==&b); 
 assert(fila_desenfileirar(f)==&c);
 assert(fila_desenfileirar(f)==NULL); 
 assert(fila_enfileirar(f,&a)==1);
 assert(fila_desenfileirar(f)==&a); 
 assert(fila_desenfileirar(g)==&c);
 
 fila_destruir(f,NULL); fila_destruir(g,NULL);
 assert(fila_enfileirar(NULL,&a)==0); 
 assert(fila_frente(NULL)==NULL); 
 assert(fila_desenfileirar(NULL)==NULL); 
 fila_destruir(NULL,NULL);
}

static void propriedade(void){
 t_fila *f=fila_criar(); 
 assert(f); 
 char *a=malloc(8),*b=malloc(8); 
 assert(a&&b);
 assert(fila_enfileirar(f,a)==1); 
 assert(fila_enfileirar(f,b)==1);
 assert(fila_desenfileirar(f)==a); free(a); 
 fila_destruir(f,liberar); 
 assert(liberadas==1);
}

static void lista_mista(void){
 int a=1,b=2,c=3,d=4,e=4; 
 t_lse *l=lse_criar(); assert(l);
 assert(lse_inserir_inicio(l,&a)==1); assert(lse_inserir_fim(l,&b)==1);
 assert(lse_remover(l,&b,cmp)==&b); assert(lse_inserir_fim(l,&c)==1);
 assert(lse_inserir_ordenado(l,&d,cmp)==1); assert(lse_inserir_ordenado(l,&e,cmp)==1);
 assert(lse_inserir_fim(l,&b)==1); assert(lse_tamanho(l)==5);
 assert(lse_remover_inicio(l)==&a); assert(lse_remover_inicio(l)==&c);
 assert(lse_remover_inicio(l)==&d); assert(lse_remover_inicio(l)==&e); assert(lse_remover_inicio(l)==&b);
 assert(lse_tamanho(l)==0); assert(lse_inserir_ordenado(l,&a,cmp)==1);
 assert(lse_remover(l,&a,cmp)==&a); assert(lse_inserir_fim(l,&b)==1);
 assert(lse_remover_inicio(l)==&b); assert(lse_tamanho(l)==0); lse_destruir(l,NULL);
}
/* Teste proprio: o ponteiro fim continua correto depois de remover o ultimo
 * no, o unico no e de inserir ordenado no final. */
static void fim_apos_remocoes(void){
 int a=1,b=2,c=3,d=4;
 t_lse *l=lse_criar(); assert(l);
 assert(lse_inserir_fim(l,&a)==1); assert(lse_inserir_fim(l,&b)==1);
 assert(lse_remover(l,&b,cmp)==&b);           /* remove o ultimo no */
 assert(lse_inserir_fim(l,&c)==1);            /* deve ligar depois de a */
 assert(lse_remover(l,&c,cmp)==&c); assert(lse_remover(l,&a,cmp)==&a); /* esvazia */
 assert(lse_tamanho(l)==0);
 assert(lse_inserir_fim(l,&d)==1);            /* fim foi zerado ao esvaziar */
 assert(lse_primeiro(l)==&d);
 assert(lse_inserir_ordenado(l,&c,cmp)==1);   /* c(3) antes de d(4) */
 assert(lse_inserir_ordenado(l,&b,cmp)==1);   /* b(2) no inicio */
 assert(lse_inserir_ordenado(l,&a,cmp)==1);   /* a(1) no inicio */
 assert(lse_inserir_fim(l,&a)==1);            /* ordenado no fim nao quebra fim */
 assert(lse_remover_inicio(l)==&a); assert(lse_remover_inicio(l)==&b);
 assert(lse_remover_inicio(l)==&c); assert(lse_remover_inicio(l)==&d);
 assert(lse_remover_inicio(l)==&a); assert(lse_remover_inicio(l)==NULL);
 assert(lse_inserir_fim(l,&b)==1); assert(lse_primeiro(l)==&b);
 lse_destruir(l,NULL);
}
int main(void){
  fifo();
  propriedade();
  lista_mista();
  fim_apos_remocoes();
  puts("M08: testes aprovados");
  return 0;
}
