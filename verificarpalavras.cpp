#include <string>

// Converte uma string para minusculas
std::string limparPalavra(const std::string& palavra) {
    std::string limpa = "";
    for (size_t i = 0; i < palavra.length(); ++i) {
        char c = palavra[i];
        if (c >= 'A' && c <= 'Z') {
            limpa += static_cast<char>(c + 32);
        } else if (c >= 'a' && c <= 'z') {
            limpa += c;
        }
    }
    return limpa;
}

// Verifica se a palavra existe no dicionario
bool palavraExiste(const std::string& palavra, const std::string dicionario[], int tamanho) {
    int esq = 0;
    int dir = tamanho - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;

        if (dicionario[meio] == palavra) {
            return true;
        }
        if (dicionario[meio] < palavra) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }
    return false;
}
