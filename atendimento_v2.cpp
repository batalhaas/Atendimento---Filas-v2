#include <iostream>
using namespace std;

// ─────────────────────────────────────────
//  Fila genérica com ponteiros (senhas)
// ─────────────────────────────────────────
struct No {
    int senha;
    No* prox;
};

struct FilaPonteiro {
    No* inicio;
    No* fim;
    int tamanho;
};

void inicializar(FilaPonteiro& f) {
    f.inicio  = nullptr;
    f.fim     = nullptr;
    f.tamanho = 0;
}

bool vazia(const FilaPonteiro& f) {
    return f.inicio == nullptr;
}

void enfileirar(FilaPonteiro& f, int valor) {
    No* novo    = new No;
    novo->senha = valor;
    novo->prox  = nullptr;
    if (vazia(f))
        f.inicio = novo;
    else
        f.fim->prox = novo;
    f.fim = novo;
    f.tamanho++;
}

int desenfileirar(FilaPonteiro& f) {
    No*  temp  = f.inicio;
    int  valor = temp->senha;
    f.inicio   = f.inicio->prox;
    if (f.inicio == nullptr) f.fim = nullptr;
    delete temp;
    f.tamanho--;
    return valor;
}

void liberar(FilaPonteiro& f) {
    while (!vazia(f)) desenfileirar(f);
}

// ─────────────────────────────────────────
//  Guichê - struct com id + fila de atendidas
//  Armazenados em uma Lista encadeada
// ─────────────────────────────────────────
struct Guiche {
    int id;
    FilaPonteiro senhasAtendidas;
};

struct NoGuiche {
    Guiche*   dado;
    NoGuiche* prox;
};

struct ListaGuiches {
    NoGuiche* inicio;
    int       tamanho;
};

void inicializar(ListaGuiches& l) {
    l.inicio  = nullptr;
    l.tamanho = 0;
}

// Insere um novo guichê no início da lista
void inserirGuiche(ListaGuiches& l, int idGuiche) {
    Guiche* novoGuiche = new Guiche;
    novoGuiche->id = idGuiche;
    inicializar(novoGuiche->senhasAtendidas);

    NoGuiche* novoNo = new NoGuiche;
    novoNo->dado = novoGuiche;
    novoNo->prox = l.inicio;
    l.inicio     = novoNo;
    l.tamanho++;
}

// Busca um guichê pelo id. Retorna nullptr caso não encontre.
Guiche* buscarGuiche(const ListaGuiches& l, int idGuiche) {
    NoGuiche* atual = l.inicio;
    while (atual != nullptr) {
        if (atual->dado->id == idGuiche)
            return atual->dado;
        atual = atual->prox;
    }
    return nullptr;
}

void liberar(ListaGuiches& l) {
    NoGuiche* atual = l.inicio;
    while (atual != nullptr) {
        NoGuiche* temp = atual;
        liberar(atual->dado->senhasAtendidas);
        delete atual->dado;
        atual = atual->prox;
        delete temp;
    }
    l.inicio  = nullptr;
    l.tamanho = 0;
}

// ─────────────────────────────────────────
//  Programa principal
// ─────────────────────────────────────────
int main() {
    FilaPonteiro senhasGeradas;
    ListaGuiches guiches;
    inicializar(senhasGeradas);
    inicializar(guiches);

    int controleSenha  = 0;
    int controleGuiche  = 0;
    int totalAtendidas  = 0;
    int opcao;

    do {
        cout << "\n=========================================\n";
        cout << " Senhas aguardando atendimento: " << senhasGeradas.tamanho << "\n";
        cout << " Guiches abertos para atendimento: " << guiches.tamanho << "\n";
        cout << "=========================================\n";
        cout << " 0 - Sair\n";
        cout << " 1 - Gerar senha\n";
        cout << " 2 - Abrir guiche\n";
        cout << " 3 - Realizar atendimento\n";
        cout << " 4 - Listar senhas atendidas\n";
        cout << "-----------------------------------------\n";
        cout << " Opcao: ";
        cin  >> opcao;

        switch (opcao) {
            case 0:
                if (!vazia(senhasGeradas)) {
                    cout << "\n [!] Nao e possivel sair com senhas na fila!\n";
                    cout << "     Ainda ha " << senhasGeradas.tamanho
                         << " senha(s) aguardando atendimento.\n";
                    opcao = -1;
                } else {
                    cout << "\n Encerrando o sistema...\n";
                    cout << " Total de senhas atendidas: " << totalAtendidas << "\n";
                }
                break;

            case 1:
                controleSenha++;
                enfileirar(senhasGeradas, controleSenha);
                cout << "\n [+] Senha " << controleSenha << " gerada e enfileirada!\n";
                break;

            case 2: {
                controleGuiche++;
                inserirGuiche(guiches, controleGuiche);
                cout << "\n [+] Guiche " << controleGuiche << " aberto para atendimento!\n";
                break;
            }

            case 3: {
                if (guiches.tamanho == 0) {
                    cout << "\n [!] Nenhum guiche aberto. Abra um guiche antes de atender.\n";
                    break;
                }
                if (vazia(senhasGeradas)) {
                    cout << "\n [!] Nenhuma senha aguardando atendimento.\n";
                    break;
                }

                int idGuiche;
                cout << "\n Informe o id do guiche que esta chamando: ";
                cin >> idGuiche;

                Guiche* g = buscarGuiche(guiches, idGuiche);
                if (g == nullptr) {
                    cout << "\n [!] Guiche " << idGuiche << " nao encontrado.\n";
                    break;
                }

                int atendida = desenfileirar(senhasGeradas);
                enfileirar(g->senhasAtendidas, atendida);
                totalAtendidas++;
                cout << "\n [v] Guiche " << idGuiche
                     << " atendendo senha: " << atendida << "\n";
                break;
            }

            case 4: {
                if (guiches.tamanho == 0) {
                    cout << "\n [!] Nenhum guiche aberto.\n";
                    break;
                }

                int idGuiche;
                cout << "\n Informe o id do guiche: ";
                cin >> idGuiche;

                Guiche* g = buscarGuiche(guiches, idGuiche);
                if (g == nullptr) {
                    cout << "\n [!] Guiche " << idGuiche << " nao encontrado.\n";
                    break;
                }

                cout << "\n Senhas atendidas pelo guiche " << idGuiche << ":\n";
                if (vazia(g->senhasAtendidas)) {
                    cout << " (nenhuma senha atendida ainda)\n";
                } else {
                    No* atual = g->senhasAtendidas.inicio;
                    while (atual != nullptr) {
                        cout << " - Senha " << atual->senha << "\n";
                        atual = atual->prox;
                    }
                }
                break;
            }

            default:
                cout << "\n [!] Opcao invalida. Tente novamente.\n";
        }

    } while (opcao != 0);

    liberar(senhasGeradas);
    liberar(guiches);
    return 0;
}
