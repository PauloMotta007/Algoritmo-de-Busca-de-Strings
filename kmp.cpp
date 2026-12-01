#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "verificarpalavras.hpp"
#include <limits>
using namespace std;

vector<int> vetorLps(const string& padrao){
    int m = padrao.size();
    vector<int> lps(m,0);
    int i = 1, tam = 0;
    while(i < m){
        if(padrao[i] == padrao[tam]){
            tam++;
            lps[i] = tam;
            i++;
        }else{
            if(tam != 0){
                tam = lps[tam - 1];
            }else{
                lps[i] = 0;
                i++;
            }
        }

    }
    return lps;
}

bool letraOuDigito(unsigned char c){
    return isalnum(c) != 0;
}
string extrairTrecho(const string& texto, size_t inicio, size_t tamanho, size_t margem = 30) {
    size_t inicioTrecho = (inicio > margem) ? (inicio - margem) : 0;
    size_t fimOriginal = inicio + tamanho;
    size_t fimTrecho = std::min(texto.size(), fimOriginal + margem);

    std::string trecho = texto.substr(inicioTrecho, fimTrecho - inicioTrecho);

    for (char& ch : trecho) {
        if (ch == '\n' || ch == '\r') {
            ch = ' ';
        }
    }

    std::string resultado;
    if (inicioTrecho > 0) {
        resultado += "...";
    }
    resultado += trecho;
    if (fimTrecho < texto.size()) {
        resultado += "...";
    }

    return resultado;
}
bool palavraCompl(const string& texto, size_t ini, size_t tam){
    size_t fim = ini + tam;
    bool esq = (ini == 0) || !letraOuDigito(static_cast<unsigned char>(texto[ini - 1]));
    bool dir = (fim == texto.size()) || !letraOuDigito(static_cast<unsigned char>(texto[fim]));
    return esq && dir;
}


bool combina(char t, char p){
    if(p == '*'){
        return letraOuDigito(t);
    }
    return p == t;
}

void wildscore(const string& texto, const string &pesquisa, size_t margem = 30){
    if(texto.empty() || pesquisa.empty()){
        cerr << "Texto ou pesquisa vazio\n";
        return;
    }
    vector<int> lps = vetorLps(pesquisa);
    size_t i = 0, j = 0;
    int numOcoro  = 0;
    while(i < texto.size()){
        if(combina(texto[i], pesquisa[j])){
            i++, j++;
        }
        if(j == pesquisa.size()){
            size_t iniOco = i -j;
            if(palavraCompl(texto, iniOco, pesquisa.size())){
                numOcoro++;
                string trecho = extrairTrecho(texto, iniOco, pesquisa.size(), margem);
                cout << "Ocorrencai Nº: " << numOcoro << " | " << trecho << "\n";
            }
            j = lps[j - 1];
        }else if(i < texto.size() && !combina(texto[i], pesquisa[j])){
            if(j != 0){
                j = lps[j - 1];
            }else{
                i++;
            }
        }
        
    }
    if(numOcoro == 0){
            cout << "Nenhuma ocorrencia encontrada para " << pesquisa << "\n";
    }
}

void buscaAproximadaNoTexto(const string& texto, const string& alvo, int maxDist = 2, size_t margem = 30) {
    string alvoLimpo = limparPalavra(alvo);
    if (alvoLimpo.empty()) {
        cout << "Palavra invalida para busca aproximada.\n";
        return;
    }

    int numOcor = 0;
    size_t i = 0;
    while (i < texto.size()) {
        if (letraOuDigito(static_cast<unsigned char>(texto[i]))) {
            size_t ini = i;
            while (i < texto.size() && letraOuDigito(static_cast<unsigned char>(texto[i]))) {
                i++;
            }
            size_t tam = i - ini;
            string palavraTexto = texto.substr(ini, tam);
            string palavraLimpa = limparPalavra(palavraTexto);

            // distancia() usa matriz[64][64], entao garante limite seguro
            if (!palavraLimpa.empty() && palavraLimpa.size() < 63 && alvoLimpo.size() < 63) {
                int dist = distancia(alvoLimpo, palavraLimpa);
                if (dist <= maxDist) {
                    numOcor++;
                    string trecho = extrairTrecho(texto, ini, tam, margem);
                    cout << "Ocorrencia N.: " << numOcor
                         << " (dist=" << dist << ", palavra=\"" << palavraTexto << "\") | "
                         << trecho << "\n";
                }
            }
        } else {
            i++;
        }
    }

    if (numOcor == 0) {
        cout << "Nenhuma ocorrencia aproximada encontrada para \"" << alvo << "\".\n";
    } else {
        cout << "\nTotal de ocorrencias aproximadas: " << numOcor << "\n";
    }
}

int main() {
    string nomeTexto = "dom-casmurro.txt";
    ifstream arquivo(nomeTexto);
    if (!arquivo.is_open()) {
        cerr << "Erro ao abrir o arquivo \"" << nomeTexto << "\".\n";
        return 1;
    }

    ostringstream buffer;
    buffer << arquivo.rdbuf();
    string texto = buffer.str();
    arquivo.close();

    // Carrega dicionario opcional para correcao ortografica 
    const int MAX_DIC = 246000;
    static string dicionario[MAX_DIC];
    int tamanhoDic = carregarDicionario("br-sem-acentos.txt", dicionario, MAX_DIC);
    if (tamanhoDic > 0) {
        ordenarDicionario(dicionario, tamanhoDic);
    }

    int opcao = -1;
    while (opcao != 0) {
        cout << "      MENU  \n";
        cout << "Arquivo carregado: " << nomeTexto << " (" << texto.size() << " bytes)\n";
        cout << "Dicionario: " << (tamanhoDic > 0 ? to_string(tamanhoDic) + " palavras" : "nao carregado (dicionario.txt)") << "\n";
        cout << "1. Buscar palavra no texto (use '*' para substituir qualquer letra)\n";
        cout << "2. Buscar palavra aproximada no texto (tolerancia de erros)\n";
        cout << "3. Verificar ortografia de uma palavra e sugerir correcoes\n";
        cout << "4. Verificar erros ortograficos em todo o arquivo (" << nomeTexto << ")\n";
        cout << "0. Sair\n";
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Digite um numero.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (opcao == 1) {
            string palavra;
            cout << "Digite a palavra busacda: ";
            getline(cin, palavra);
            wildscore(texto, palavra, 30);

        } else if (opcao == 2) {
            string palavra;
            int maxDist;
            cout << "Digite a palavra para busca aproximada: ";
            getline(cin, palavra);
            cout << "Distancia maxima de edicao (um numero): ";
            if (!(cin >> maxDist) || maxDist < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                maxDist = 2;
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            buscaAproximadaNoTexto(texto, palavra, maxDist, 30);

        } else if (opcao == 3) {
            if (tamanhoDic == 0) {
                cout << "Crie ou forneca o arquivo \"dicionario.txt\" para usar esta opcao.\n";
                continue;
            }
            string palavra;
            cout << "Digite a palavra para verificar: ";
            getline(cin, palavra);
            string limpa = limparPalavra(palavra);

            if (limpa.empty()) {
                cout << "Palavra vazia ou invalida.\n";
            } else if (palavraExiste(limpa, dicionario, tamanhoDic)) {
                cout << "A palavra \"" << limpa << "\" esta correta (encontrada no dicionario).\n";
            } else {
                cout << "A palavra \"" << limpa << "\" NAO consta no dicionario.\n";
                string sugestoes[10];
                int qtd = sugerirCorrecoes(limpa, dicionario, tamanhoDic, sugestoes, 10);
                if (qtd > 0) {
                    cout << "Sugestoes: ";
                    for (int k = 0; k < qtd; ++k) {
                        cout << sugestoes[k] << (k + 1 < qtd ? ", " : "\n");
                    }
                } else {
                    cout << "Nenhuma sugestao proxima encontrada.\n";
                }
            }

        } else if (opcao == 4) {
            if (tamanhoDic == 0) {
                cout << "Crie ou forneca o arquivo \"dicionario.txt\" para usar esta opcao.\n";
                continue;
            }
            const int MAX_ERROS = 500;
            string erros[MAX_ERROS];
            int totalErros = verificarErros(texto, dicionario, tamanhoDic, erros, MAX_ERROS);

            cout << "Total de palavras nao encontradas no dicionario (limite " << MAX_ERROS << "): " << totalErros << "\n";
            for (int k = 0; k < totalErros; ++k) {
                string sugestoes[5];
                int qtd = sugerirCorrecoes(erros[k], dicionario, tamanhoDic, sugestoes, 5);
                cout << "- " << erros[k];
                if (qtd > 0) {
                    cout << " -> sugestoes: ";
                    for (int s = 0; s < qtd; ++s) {
                        cout << sugestoes[s] << (s + 1 < qtd ? ", " : "");
                    }
                }
                cout << "\n";
            }

        } else if (opcao != 0) {
            cout << "Opcao invalida.\n";
        }
    }

    return 0;
}