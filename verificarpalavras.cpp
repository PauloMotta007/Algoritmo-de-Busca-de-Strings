#include <string>
#include <fstream>

std::string limparPalavra(std::string palavra) {
    const std::string comAcento[] = {
        "á", "à", "ã", "â", "ä", "Á", "À", "Ã", "Â", "Ä",
        "é", "è", "ê", "ë", "É", "È", "Ê", "Ë",
        "í", "ì", "î", "ï", "Í", "Ì", "Î", "Ï",
        "ó", "ò", "õ", "ô", "ö", "Ó", "Ò", "Õ", "Ô", "Ö",
        "ú", "ù", "û", "ü", "Ú", "Ù", "Û", "Ü",
        "ç", "Ç"
    };
    const std::string semAcento[] = {
        "a", "a", "a", "a", "a", "a", "a", "a", "a", "a",
        "e", "e", "e", "e", "e", "e", "e", "e",
        "i", "i", "i", "i", "i", "i", "i", "i",
        "o", "o", "o", "o", "o", "o", "o", "o", "o", "o",
        "u", "u", "u", "u", "u", "u", "u", "u",
        "c", "c"
    };

    // Substitui cada caractere acentuado pela letra
    for (size_t i = 0; i < 46; ++i) {
        size_t pos = 0;
        while ((pos = palavra.find(comAcento[i], pos)) != std::string::npos) {
            palavra.replace(pos, comAcento[i].length(), semAcento[i]);
            pos += semAcento[i].length();
        }
    }

    // Converte uma string para minusculas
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

// Ordena o dicionario pra casos especificos
void ordenarDicionario(std::string dicionario[], int tamanho) {
    for (int i = 1; i < tamanho; ++i) {
        std::string chave = dicionario[i];
        int j = i - 1;

        while (j >= 0 && dicionario[j] > chave) {
            dicionario[j + 1] = dicionario[j];
            j = j - 1;
        }
        dicionario[j + 1] = chave;
    }
}

// Carrega o dicionario, limpa cada palavra e ordena o array
int carregarDicionario(const std::string& nomeArquivo, std::string dicionario[], int maxPalavras) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        return 0;
    }

    std::string linha;
    int count = 0;

    while (std::getline(arquivo, linha) && count < maxPalavras) {
        std::string limpa = limparPalavra(linha);
        if (!limpa.empty()) {
            dicionario[count] = limpa;
            count++;
        }
    }

    arquivo.close();

    return count;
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

// Recebe o dicionario e preenche o array de erros encontrados
int verificarErros(
    const std::string& texto,
    const std::string dicionario[],
    int tamanhoDic,
    std::string errosEncontrados[],
    int maxErros)
{
    std::string palavraAtual = "";
    int totalErros = 0;

    for (size_t i = 0; i <= texto.length(); ++i) {
        bool ehEspaco = (i == texto.length()) ||
                        (texto[i] == ' ' || texto[i] == '\t' || texto[i] == '\n' || texto[i] == '\r');

        if (!ehEspaco) {
            palavraAtual += texto[i];
        } else {
            if (!palavraAtual.empty()) {
                std::string limpa = limparPalavra(palavraAtual);

                if (!limpa.empty()) {
                    if (!palavraExiste(limpa, dicionario, tamanhoDic)) {
                        if (totalErros < maxErros) {
                            errosEncontrados[totalErros++] = limpa;
                        }
                    }
                }

                palavraAtual = "";
            }
        }
    }

    return totalErros;
}