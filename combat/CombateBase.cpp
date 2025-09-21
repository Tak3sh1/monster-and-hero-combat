#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Personagem {
    string nome;
    int hp;
    int danoMaximo;
};

void inicializarPersonagem(Personagem* p, string nome, int hp, int danoMaximo) {
    p->nome = nome;
    p->hp = hp;
    p->danoMaximo = danoMaximo;
}

int calcularDano(int danoMaximo) {
    return rand() % (danoMaximo + 1);
}

void atacar(Personagem* atacante, Personagem* defensor) {
    int dano = calcularDano(atacante->danoMaximo);
    defensor->hp -= dano;
    
    cout << atacante->nome << " ataca " << defensor->nome 
         << " causando " << dano << " de dano!" << endl;
    cout << defensor->nome << " agora tem " << defensor->hp << " de HP." << endl;
    cout << "--------------------------------" << endl;
}

bool estaVivo(Personagem* p) {
    return p->hp > 0;
}

void simularCombate(Personagem* jogador, Personagem* monstro) {
    cout << "=== COMBATE INICIADO ===" << endl;
    cout << jogador->nome << " vs " << monstro->nome << endl;
    cout << "=========================" << endl << endl;
    
    bool vezDoJogador = true;
    
    while (estaVivo(jogador) && estaVivo(monstro)) {
        if (vezDoJogador) {
            atacar(jogador, monstro);
        } else {
            atacar(monstro, jogador);
        }
        
        vezDoJogador = !vezDoJogador; 
        
        system("pause");
        cout << endl;
    }
    
    if (estaVivo(jogador)) {
        cout << "VITORIA! " << jogador->nome << " VENCEU O COMBATE!" << endl;
    } else {
        cout << "DERROTA! " << monstro->nome << " VENCEU O COMBATE!" << endl;
    }
}

int main() {
    srand(time(0));
    
    Personagem jogador;
    Personagem monstro;
    
    inicializarPersonagem(&jogador, "Heroi", 100, 25);
    inicializarPersonagem(&monstro, "Dragao", 80, 30);
    
    cout << "=== SIMULADOR DE COMBATE ===" << endl;
    cout << "Jogador: " << jogador.hp << " HP, " << jogador.danoMaximo << " de dano maximo" << endl;
    cout << "Monstro: " << monstro.hp << " HP, " << monstro.danoMaximo << " de dano maximo" << endl;
    cout << "============================" << endl << endl;
 
    simularCombate(&jogador, &monstro);
    
    return 0;
}
