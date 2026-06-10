#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct NoFila {
    int senha;
    NoFila* prox;
};

struct Fila {
    NoFila* inicio;
    NoFila* fim;
    int tamanho;
};

struct NoLista {
    int idGuiche;
    Fila* senhasAtendidas;
    NoLista* prox;
};

struct Lista {
    NoLista* inicio;
    int tamanho;
};

void inicializarFila(Fila* f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

void inicializarLista(Lista* l) {
    l->inicio = NULL;
    l->tamanho = 0;
}

void enfileirar(Fila* f, int senha) {
    NoFila* novo = new NoFila;
    novo->senha = senha;
    novo->prox = NULL;
    
    if (f->fim == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
    f->tamanho++;
}

int desenfileirar(Fila* f) {
    if (f->inicio == NULL) {
        return -1;
    }
    
    NoFila* temp = f->inicio;
    int senha = temp->senha;
    f->inicio = f->inicio->prox;
    
    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    
    delete temp;
    f->tamanho--;
    return senha;
}

bool filaVazia(Fila* f) {
    return f->inicio == NULL;
}

void adicionarGuiche(Lista* l, int id) {
    NoLista* novo = new NoLista;
    novo->idGuiche = id;
    novo->senhasAtendidas = new Fila;
    inicializarFila(novo->senhasAtendidas);
    novo->prox = l->inicio;
    l->inicio = novo;
    l->tamanho++;
}

NoLista* buscarGuiche(Lista* l, int id) {
    NoLista* atual = l->inicio;
    while (atual != NULL) {
        if (atual->idGuiche == id) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

void listarSenhasAtendidas(NoLista* guiche) {
    if (guiche == NULL) {
        cout << "Guichê não encontrado!" << endl;
        return;
    }
    
    if (filaVazia(guiche->senhasAtendidas)) {
        cout << "Nenhuma senha atendida por este guichê ainda." << endl;
        return;
    }
    
    cout << "Senhas atendidas pelo guichê " << guiche->idGuiche << ": ";
    NoFila* atual = guiche->senhasAtendidas->inicio;
    while (atual != NULL) {
        cout << atual->senha << " ";
        atual = atual->prox;
    }
    cout << endl;
}

void liberarFila(Fila* f) {
    while (!filaVazia(f)) {
        desenfileirar(f);
    }
}

void liberarLista(Lista* l) {
    NoLista* atual = l->inicio;
    while (atual != NULL) {
        NoLista* temp = atual;
        liberarFila(atual->senhasAtendidas);
        delete atual->senhasAtendidas;
        atual = atual->prox;
        delete temp;
    }
    l->inicio = NULL;
    l->tamanho = 0;
}

int main() {
    Fila senhasGeradas;
    inicializarFila(&senhasGeradas);
    
    Lista guiches;
    inicializarLista(&guiches);
    
    int contadorSenhas = 0;
    int totalAtendidas = 0;
    int opcao;
    
    do {
        cout << "\n========================================" << endl;
        cout << "Senhas aguardando: " << senhasGeradas.tamanho << endl;
        cout << "Guichês abertos: " << guiches.tamanho << endl;
        cout << "========================================" << endl;
        cout << "0. Sair" << endl;
        cout << "1. Gerar senha" << endl;
        cout << "2. Abrir guichê" << endl;
        cout << "3. Realizar atendimento" << endl;
        cout << "4. Listar senhas atendidas" << endl;
        cout << "Opção: ";
        cin >> opcao;
        
        switch(opcao) {
            case 0: {
                if (!filaVazia(&senhasGeradas)) {
                    cout << "\nNão é possível encerrar! Ainda há " << senhasGeradas.tamanho << " senha(s) aguardando atendimento." << endl;
                    opcao = -1;
                }
                break;
            }
            case 1: {
                contadorSenhas++;
                enfileirar(&senhasGeradas, contadorSenhas);
                cout << "\nSenha " << contadorSenhas << " gerada com sucesso!" << endl;
                break;
            }
            case 2: {
                int id;
                cout << "\nDigite o ID do novo guichê: ";
                cin >> id;
                
                if (buscarGuiche(&guiches, id) != NULL) {
                    cout << "Guichê com ID " << id << " já existe!" << endl;
                } else {
                    adicionarGuiche(&guiches, id);
                    cout << "Guichê " << id << " aberto com sucesso!" << endl;
                }
                break;
            }
            case 3: {
                if (filaVazia(&senhasGeradas)) {
                    cout << "\nNão há senhas aguardando atendimento!" << endl;
                    break;
                }
                
                int id;
                cout << "\nDigite o ID do guichê: ";
                cin >> id;
                
                NoLista* guiche = buscarGuiche(&guiches, id);
                if (guiche == NULL) {
                    cout << "Guichê não encontrado!" << endl;
                    break;
                }
                
                int senha = desenfileirar(&senhasGeradas);
                enfileirar(guiche->senhasAtendidas, senha);
                totalAtendidas++;
                cout << "\nGuichê " << id << " atendeu a senha " << senha << endl;
                break;
            }
            case 4: {
                int id;
                cout << "\nDigite o ID do guichê: ";
                cin >> id;
                
                NoLista* guiche = buscarGuiche(&guiches, id);
                listarSenhasAtendidas(guiche);
                break;
            }
            default: {
                cout << "\nOpção inválida!" << endl;
                break;
            }
        }
    } while (opcao != 0);
    
    cout << "\n========================================" << endl;
    cout << "Programa encerrado!" << endl;
    cout << "Total de senhas atendidas: " << totalAtendidas << endl;
    cout << "========================================" << endl;
    
    liberarFila(&senhasGeradas);
    liberarLista(&guiches);
    
    return 0;
}