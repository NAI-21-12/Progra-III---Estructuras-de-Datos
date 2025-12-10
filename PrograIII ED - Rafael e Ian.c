/***********************************************************************
 * 			Problemas no tradicionales resueltos con grafos			   *
 ***********************************************************************
 
 - Reconstrucción de ADN (ensamblaje de genomas):
	Las secuencias cortas obtenidas al secuenciar ADN se representan
	como nodos que se conectan si se solapan (un genoma se usa para dos
	proteínas).
 
 - Reconocimiento de expresiones faciales:
	Un rostro se describe como una red de puntos anatómicos conectados.
	Por lo que se pueden clasificar emociones al detectar patrones
	estructurales en un grafo geométrico.

 - Geometry Dash:
	

 **********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> //Para el random
#define INFINITO 1000000000

char eleccion;


struct Arista{
    int destino;
    int peso;
    struct Arista* sigt;
};

struct Grafo{
    int num_nodos;
    //Es la lista de aristas de cada nodo,
    //otros_nodos[0] son los del nodo 0 y así
    struct Arista** otros_nodos;
};

/*
Crea un grafo con el tamano que se le pase a la función
*/
struct Grafo* crear_grafo(int tamano){
    struct Grafo* nuevo_grafo = malloc(sizeof(struct Grafo));
    nuevo_grafo -> num_nodos = tamano;
    nuevo_grafo -> otros_nodos = malloc(tamano * sizeof(struct Arista*));

    for (int i = 0; i < tamano ; i++){
        nuevo_grafo->otros_nodos[i] = NULL;
    }

    return nuevo_grafo;
}

void nueva_arista(struct Grafo* grafo, int origen, int destino, int peso){
    struct Arista* arista_nueva = malloc(sizeof(struct Arista));
    arista_nueva -> destino = destino;
    arista_nueva ->peso = peso;
    arista_nueva -> sigt = grafo->otros_nodos[origen];
    grafo->otros_nodos[origen] = arista_nueva;
}

void crear_grafo_aleatorio(struct Grafo* grafo, int peso_maximo, float probabilidad){
    for (int i = 0; i < grafo->num_nodos;i++){
        for(int j = i+1; j < grafo->num_nodos; j++){
            //Esto crea un número random entre 0 y 1 para la probabilidad de que
            //nodos estén conectados
            if ((float)rand()/RAND_MAX < probabilidad){
                int peso = (rand() % peso_maximo) +1;
                nueva_arista(grafo,i,j,peso);
                nueva_arista(grafo,j,i,peso);
            }
        }
    }
}
    
void imprimir_grafo(struct Grafo* grafo){
    for(int i = 0; i < grafo->num_nodos;i++){
        printf("Punto %d a ",i);
        struct Arista* auxiliar = grafo->otros_nodos[i];
        while(auxiliar){
            printf("Punto %d -> %d M de camino\n",auxiliar->destino,auxiliar->peso);
            auxiliar = auxiliar->sigt;
        }
        printf("\n");
    }
}

void dijkstra(struct Grafo* grafo, int inicio){
    int numero = grafo->num_nodos;
    int distancia[numero];
    int visitado[numero];

    for (int i = 0; i < numero; i++){
        distancia[i] = INFINITO;
        visitado[i] = 0;
    }
    distancia[inicio] = 0;

    for(int i = 0; i < numero; i++){
        int u = -1;
        int distancia_minima = INFINITO;

        for(int j = 0;j<numero;j++){
            if(!visitado[j] && distancia[j] < distancia_minima){
                distancia_minima = distancia[j];

                u = j;
            }
        }
    if(u == -1){
        break;
    }
    visitado[u] = 1;

    struct Arista* auxiliar = grafo->otros_nodos[u];
    while(auxiliar != NULL){
        int v = auxiliar->destino;
        int peso = auxiliar->peso;
    
        if(!visitado[v] && distancia[u] + peso < distancia[v]){
            distancia[v] = distancia[u] + peso;
        }
        auxiliar = auxiliar->sigt;
    }
    }
    printf("Distancia desde %d\n",inicio);
    for(int i = 0; i < numero; i++){
        if(distancia[i] == INFINITO){
            printf(" Nodo %d no alcanzable\n",i);
        } else{
            printf(" Nodo %d: %d\n",i,distancia[i]);
        }
    }



}


void bfs(struct Grafo* grafo, int inicio){
    int numero = grafo->num_nodos;
    int distancia[numero];
    int visitado[numero];

    // Inicializar distancias en "infinito" y visitados en 0
    for(int i = 0; i < numero; i++){
        distancia[i] = INFINITO;
        visitado[i] = 0;
    }

    // Cola manual
    int cola[numero];
    int frente = 0, fondo = 0;

    // Empezamos
    distancia[inicio] = 0;
    visitado[inicio] = 1;
    cola[fondo++] = inicio;

    while(frente < fondo){
        int u = cola[frente++];
        
        struct Arista* aux = grafo->otros_nodos[u];
        while(aux != NULL){
            int v = aux->destino;

            if(!visitado[v]){
                visitado[v] = 1;
                distancia[v] = distancia[u] + 1;  // Cada arista vale 1 en BFS
                cola[fondo++] = v;
            }
            aux = aux->sigt;
        }
    }

    //Imprimir resultados
    for(int i = 0; i < numero; i++){
        if(distancia[i] == INFINITO){
            printf(" Nodo %d no alcanzable\n", i);
        } else{
            printf(" Nodo %d: %d saltos\n", i, distancia[i]);
        }
    }
}


//Función que establece la variable global elección según lo que elija el usuario
void escoger_orden(){
    printf("¿Qué algoritmo quieres usar para salir del laberinto lo más rpido posible?\n"
		   "A) Dijkstra\nB) Recorrido por anchura\n");
           
    eleccion = getchar();
    getchar();
    if(eleccion  == 'A' || eleccion == 'B'
       || eleccion  == 'a' || eleccion == 'b'){
        return;
        
    } else{
        printf("\n-----------------------------"
               "\n-Esa no es una opción válida-"
			   "\n-----------------------------\n\n");
        return escoger_orden();
    }
}


//Función main que corre el programa
int main(){
    srand(time(NULL));
    int numero = 5;
    //El peso máximo que puede haber entre dos nodos
    int peso_maximo = 10;
    //La probabilidad de que los nodos estén conectados
    float probabilidad = 1.0;
    struct Grafo* grafo = crear_grafo(numero);
    crear_grafo_aleatorio(grafo,peso_maximo,probabilidad);
    
    printf("Estás atrapado en un laberinto que tiene ciertos puntos\n"
		   "estratégicos conectados entre sí numerados de la siguiente manera:\n\n");
    
    imprimir_grafo(grafo);
    
    escoger_orden();
	if(eleccion == 'A' || eleccion == 'a'){
		printf("\n\nGrafo ordenado por Dijkstra:\n\n");
		dijkstra(grafo,0);
	
	} else{
		printf("\n\nGrafo ordenado por recorrido por anchura:\n\n");
		bfs(grafo, 0);
		}
			
    return 0;

}
