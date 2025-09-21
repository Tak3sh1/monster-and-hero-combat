#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Personagem {
    string nome;
    int hp;
    int hpMaximo;
    int danoMaximo;
    int danoBase;
};

void inicializarPersonagem(Personagem* p, string nome, int hp, int danoMaximo) {
    p->nome = nome;
    p->hp = hp;
    p->hpMaximo = hp;
    p->danoMaximo = danoMaximo;
    p->danoBase = danoMaximo;
}

int calcularDano(int danoMaximo) {
    return rand() % (danoMaximo + 1);
}

void curarJogador(Personagem* jogador, int porcentagem) {
    int cura = (jogador->hpMaximo * porcentagem) / 100;
    jogador->hp += cura;
    
    if (jogador->hp > jogador->hpMaximo) {
        jogador->hp = jogador->hpMaximo;
    }
    
    cout << "O Healer curou " << jogador->nome << " em " << porcentagem 
         << "%! Recuperou " << cura << " de HP." << endl;
    cout << jogador->nome << " agora tem " << jogador->hp << " de HP." << endl;
    cout << "--------------------------------" << endl;
}

void reduzirDanoMonstro(Personagem* monstro, int porcentagem) {
    int reducao = (monstro->danoBase * porcentagem) / 100;
    monstro->danoMaximo -= reducao;
    
    if (monstro->danoMaximo < 0) {
        monstro->danoMaximo = 0;
    }
    
    cout << "O Debufer reduziu o dano do " << monstro->nome 
         << " em " << porcentagem << "%!" << endl;
    cout << monstro->nome << " agora causa no maximo " 
         << monstro->danoMaximo << " de dano." << endl;
    cout << "--------------------------------" << endl;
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

bool chanceAtivacao() {
    return (rand() % 100) < 30;
}

void simularCombate(Personagem* jogador, Personagem* monstro) {
    cout << "=== COMBATE INICIADO ===" << endl;
    cout << jogador->nome << " vs " << monstro->nome << endl;
    cout << "=========================" << endl << endl;
    
    bool vezDoJogador = true;
    int turno = 0;
    
    while (estaVivo(jogador) && estaVivo(monstro)) {
        turno++;
        cout << "=== TURNO " << turno << " ===" << endl;
        
        if (vezDoJogador) {
            atacar(jogador, monstro);
        } else {
            atacar(monstro, jogador);
        }
        
        if (!vezDoJogador && chanceAtivacao()) {
            curarJogador(jogador, 20); 
        }
        
        if (vezDoJogador && chanceAtivacao()) {
            reduzirDanoMonstro(monstro, 25); 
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
    cout << "Party: Healer (cura 20% do HP) e Debufer (reduz dano em 25%)" << endl;
    cout << "Ambos tem 30% de chance de ativacao por turno" << endl;
    cout << "============================" << endl << endl;
    
    simularCombate(&jogador, &monstro);
    
    return 0;
}