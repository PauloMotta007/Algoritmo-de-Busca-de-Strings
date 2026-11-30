#include <string>
#include <fstream>

// Numero 5:
std::string limparPalavra(const std::string& palavra) {
    const std::string comAcento[] = {
        "á", "à", "ã", "â", "ä", "Á", "À", "Ã", "Â", "Ä",
        "é", "è", "ê", "ë", "É", "È", "Ê", "Ë",
        "í", "ì", "î", "ï", "Í", "Ì", "Î", "Ï",
        "ó", "ò", "õ", "ô", "ö", "Ó", "Ò", "Õ", "Ô", "Ö",
        "ú", "ù", "û", "ü", "Ú", "Ù", "Û", "Ü",
        "ç", "Ç"
    };
    const char semAcento[] = {
        'a', 'a', 'a', 'a', 'a', 'a', 'a', 'a', 'a', 'a',
        'e', 'e', 'e', 'e', 'e', 'e', 'e', 'e',
        'i', 'i', 'i', 'i', 'i', 'i', 'i', 'i',
        'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o',
        'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u',
        'c', 'c'
    };

std::string limpa = "";

    for (size_t i = 0; i < palavra.length(); ++i) {
        char c = palavra[i];

        // Substitui letras sem acento
        if (c >= 'A' && c <= 'Z') {
            limpa += static_cast<char>(c + 32);
        } else if (c >= 'a' && c <= 'z') {
            limpa += c;
        }
        // Letras acentuadas
        else if (i + 1 < palavra.length()) {
            for (size_t k = 0; k < 46; ++k) {
                if (palavra[i] == comAcento[k][0] && palavra[i + 1] == comAcento[k][1]) {
                    limpa += semAcento[k];
                    ++i;
                    break;
                }
            }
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


// Numero 6:
// Calcula o numero minimo de edicoes entre duas palavras
int distancia(const std::string& s1, const std::string& s2) {
    int len1 = static_cast<int>(s1.length());
    int len2 = static_cast<int>(s2.length());

    int matriz[64][64];

    for (int i = 0; i <= len1; ++i) 
        matriz[i][0] = i;
    for (int j = 0; j <= len2; ++j) 
        matriz[0][j] = j;

    for (int i = 1; i <= len1; ++i) {
        for (int j = 1; j <= len2; ++j) {
            int custo = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

            int remocao = matriz[i - 1][j] + 1;
            int adicao = matriz[i][j - 1] + 1;
            int substituicao = matriz[i - 1][j - 1] + custo;

            // Menor valor entre as tres operacoes
            int menor = remocao;
            if (adicao < menor) menor = adicao;
            if (substituicao < menor) menor = substituicao;

            matriz[i][j] = menor;
        }
    }

    return matriz[len1][len2];
}

// Busca no dicionario as palavras mais proximas da palavra errada
int sugerirCorrecoes(
    const std::string& palavraErrada,
    const std::string dicionario[],
    int tamanhoDic,
    std::string sugestoes[],
    int maxSugestoes)
{
    int distancias[50]; // Guarda a distancia de cada sugestao encontrada
    int totalSugestoes = 0;
    int tamErrada = static_cast<int>(palavraErrada.length());

    for (int i = 0; i < tamanhoDic; ++i) {
        int tamDic = static_cast<int>(dicionario[i].length());

        // Ignora palavras com diferenca de tamanho maior que 2 letras
        int difTamanho = tamErrada - tamDic;
        if (difTamanho < 0) difTamanho = -difTamanho;
        if (difTamanho > 2) continue;

        int dist = distancia(palavraErrada, dicionario[i]);

        if (dist <= 2) {
            if (totalSugestoes < maxSugestoes) {
                sugestoes[totalSugestoes] = dicionario[i];
                distancias[totalSugestoes] = dist;
                totalSugestoes++;
            } else {
                // Substitui a pior sugestao por uma melhor caso o array esteja cheio
                int piorIdx = 0;
                for (int k = 1; k < maxSugestoes; ++k) {
                    if (distancias[k] > distancias[piorIdx]) {
                        piorIdx = k;
                    }
                }
                if (dist < distancias[piorIdx]) {
                    sugestoes[piorIdx] = dicionario[i];
                    distancias[piorIdx] = dist;
                }
            }
        }
    }

    // Ordena as sugestoes finais da menor distancia para a maior
    for (int i = 1; i < totalSugestoes; ++i) {
        std::string chavePalavra = sugestoes[i];
        int chaveDist = distancias[i];
        int j = i - 1;

        while (j >= 0 && distancias[j] > chaveDist) {
            sugestoes[j + 1] = sugestoes[j];
            distancias[j + 1] = distancias[j];
            j--;
        }
        sugestoes[j + 1] = chavePalavra;
        distancias[j + 1] = chaveDist;
    }

    return totalSugestoes;
}