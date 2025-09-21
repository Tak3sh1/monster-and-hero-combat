#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>

using namespace std;

struct Personagem {
    string nome;
    int hp;
    int hpMaximo;
    int danoMaximo;
    int danoBase;
    int acuracia;
    int acuraciaBase;
    int velocidade;
    int contadorVelocidade;
};

struct OrdenarPorVelocidade {
    bool operator()(Personagem* a, Personagem* b) {
        return a->velocidade > b->velocidade;
    }
};

void inicializarPersonagem(Personagem* p, string nome, int hp, int danoMaximo, int acuracia, int velocidade) {
    p->nome = nome;
    p->hp = hp;
    p->hpMaximo = hp;
    p->danoMaximo = danoMaximo;
    p->danoBase = danoMaximo;
    p->acuracia = acuracia;
    p->acuraciaBase = acuracia;
    p->velocidade = velocidade;
    p->contadorVelocidade = 0;
}

bool acertouAtaque(int acuracia) {
    return (rand() % 100) < acuracia;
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

void reduzirAcuraciaJogador(Personagem* jogador, int porcentagem) {
    int reducao = (jogador->acuraciaBase * porcentagem) / 100;
    jogador->acuracia -= reducao;
    
    if (jogador->acuracia < 0) {
        jogador->acuracia = 0;
    }
    
    cout << "O " << jogador->nome << " teve sua acuracia reduzida em " 
         << porcentagem << "% pelo monstro!" << endl;
    cout << jogador->nome << " agora tem " << jogador->acuracia 
         << "% de chance de acerto." << endl;
    cout << "--------------------------------" << endl;
}

void atacar(Personagem* atacante, Personagem* defensor) {
    if (acertouAtaque(atacante->acuracia)) {
        int dano = calcularDano(atacante->danoMaximo);
        defensor->hp -= dano;
        
        cout << atacante->nome << " ataca " << defensor->nome 
             << " causando " << dano << " de dano!" << endl;
        cout << defensor->nome << " agora tem " << defensor->hp << " de HP." << endl;
    } else {
        cout << atacante->nome << " errou o ataque contra " << defensor->nome << "!" << endl;
    }
    cout << "--------------------------------" << endl;
}

bool estaVivo(Personagem* p) {
    return p->hp > 0;
}

bool chanceAtivacao() {
    return (rand() % 100) < 30;
}

bool chanceEspecialMonstro() {
    return (rand() % 100) < 20;
}

Personagem* determinarProximoAtacante(vector<Personagem*>& combatentes) {
    Personagem* proximo = nullptr;
    int menorContador = 1000;
    
    for (auto p : combatentes) {
        if (estaVivo(p) && p->contadorVelocidade < menorContador) {
            menorContador = p->contadorVelocidade;
            proximo = p;
        }
    }
    
    for (auto p : combatentes) {
        if (estaVivo(p)) {
            p->contadorVelocidade -= menorContador;
        }
    }
    
    if (proximo) {
        proximo->contadorVelocidade += 100 / proximo->velocidade;
    }
    
    return proximo;
}

void simularCombate(Personagem* jogador, Personagem* monstro) {
    cout << "=== COMBATE INICIADO ===" << endl;
    cout << jogador->nome << " vs " << monstro->nome << endl;
    cout << "=========================" << endl << endl;
    
    vector<Personagem*> combatentes = {jogador, monstro};
    
    int turno = 0;
    
    while (estaVivo(jogador) && estaVivo(monstro)) {
        turno++;
        cout << "=== TURNO " << turno << " ===" << endl;
        
        Personagem* atacante = determinarProximoAtacante(combatentes);
        Personagem* defensor = (atacante == jogador) ? monstro : jogador;
        
        if (atacante == jogador) {
            atacar(jogador, monstro);
            
            if (chanceAtivacao()) {
                reduzirDanoMonstro(monstro, 25);
            }
        } else {
            atacar(monstro, jogador);
            
            if (chanceEspecialMonstro()) {
                reduzirAcuraciaJogador(jogador, 15);
            }
            
            if (chanceAtivacao()) {
                curarJogador(jogador, 20);
            }
        }
        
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
    
    inicializarPersonagem(&jogador, "Heroi", 100, 25, 80, 120);
    inicializarPersonagem(&monstro, "Dragao", 80, 30, 75, 90);
    
    cout << "=== SIMULADOR DE COMBATE ===" << endl;
    cout << "Jogador: " << jogador.hp << " HP, " << jogador.danoMaximo 
         << " de dano maximo, " << jogador.acuracia << "% de acuracia, "
         << jogador.velocidade << " de velocidade" << endl;
    cout << "Monstro: " << monstro.hp << " HP, " << monstro.danoMaximo 
         << " de dano maximo, " << monstro.acuracia << "% de acuracia, "
         << monstro.velocidade << " de velocidade" << endl;
    cout << "Party: Healer (cura 20% do HP) e Debufer (reduz dano em 25%)" << endl;
    cout << "Ambos tem 30% de chance de ativacao por turno" << endl;
    cout << "Monstro pode reduzir acuracia do jogador em 15% com 20% de chance" << endl;
    cout << "Sistema de velocidade: personagem mais rapido ataca mais vezes" << endl;
    cout << "============================" << endl << endl;
    
    simularCombate(&jogador, &monstro);
    
    return 0;
}