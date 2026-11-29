#include <iostream>
#include <chrono>
#include "cancion.h"
#include "lista_doble_circular.h"
#include "reproduccion.h"
static bool cicloValido(const ListaDobleCircular& l){
    if(l.estaVacia()) return l.getTamano()==0&&l.getCabeza()==nullptr&&l.getCola()==nullptr;
    if(l.getCola()->siguiente!=l.getCabeza()||l.getCabeza()->anterior!=l.getCola()) return false;
    NodoDoble* n=l.getCabeza();
    for(int i=0;i<l.getTamano();++i){ if(!n||!n->siguiente||n->siguiente->anterior!=n) return false; n=n->siguiente;}
    return n==l.getCabeza();
}
int main(){
    int fallos=0; auto chk=[&](bool c,const char* d){ std::cout<<(c?"  [ok]    ":"  [FALLO] ")<<d<<"\n"; if(!c) fallos++; };
    const int N=50000;
    {
        ListaDobleCircular l("Volumen");
        for(int i=1;i<=N;++i) l.insertarAlFinal(Cancion(i,"T"+std::to_string(i),"A",100+(i%300),"G"));
        chk(l.getTamano()==N&&cicloValido(l),"50 000 inserciones al final: tamano correcto y ciclo valido");
        int pasos=0; const Cancion* c0=l.obtenerCancionActual(); int id0=c0->getId();
        for(int i=0;i<N;++i){ l.siguienteCancion(); ++pasos; }
        chk(l.obtenerCancionActual()->getId()==id0,"50 000 pasos 'siguiente' (modo repetir todas) regresan a la cancion inicial");
        for(int i=0;i<N;++i) l.anteriorCancion();
        chk(l.obtenerCancionActual()->getId()==id0,"50 000 pasos 'anterior' regresan a la cancion inicial");
        for(int i=0;i<N/2;++i) l.eliminarAlInicio();
        chk(l.getTamano()==N/2&&cicloValido(l),"eliminar 25 000 al inicio: tamano 25 000 y ciclo valido");
        l.limpiar();
        chk(l.estaVacia()&&cicloValido(l),"limpiar() libera todos los nodos y deja la lista vacia y consistente");
    }
    {
        ListaDobleCircular s("Shuffle");
        const int M=5000;
        for(int i=1;i<=M;++i) s.insertarAlFinal(Cancion(i,"T","A",100,"G"));
        long long suma=0; NodoDoble* n=s.getCabeza(); for(int i=0;i<M;++i){suma+=n->dato.getId(); n=n->siguiente;}
        auto t0=std::chrono::steady_clock::now();
        GestorReproduccion::aplicarShuffleFisherYates(s,2026);
        auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-t0).count();
        long long suma2=0; n=s.getCabeza(); for(int i=0;i<M;++i){suma2+=n->dato.getId(); n=n->siguiente;}
        chk(s.getTamano()==M&&cicloValido(s)&&suma==suma2,"shuffle de 5 000 canciones conserva tamano, ciclo y contenido");
        std::cout<<"  (tiempo del shuffle con n = 5000: "<<ms<<" ms)\n";
    }
    std::cout<<"  Resultado: "<<(fallos==0?"TODO CORRECTO":"HAY FALLOS")<<"\n";
    return fallos;
}
