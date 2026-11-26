#include <string>
#include <fstream>

#include <iostream>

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

// Recebe o dicionario, marca os erros no texto e preenche o array de erros encontrados
int verificarErros(
    const std::string& texto,
    const std::string dicionario[],
    int tamanhoDic,
    std::string errosEncontrados[],
    int maxErros,
    std::string& textoMarcado)
{
    std::string palavraAtual = "";
    textoMarcado = "";
    int totalErros = 0;

    for (size_t i = 0; i <= texto.length(); ++i) {
        bool ehEspaco = (i == texto.length()) ||
                        (texto[i] == ' ' || texto[i] == '\t' || texto[i] == '\n' || texto[i] == '\r');

        if (!ehEspaco) {
            palavraAtual += texto[i];
        } else {
            if (!palavraAtual.empty()) {
                std::string limpa = limparPalavra(palavraAtual);
                bool marcadoComoErro = false;

                if (!limpa.empty()) {
                    if (!palavraExiste(limpa, dicionario, tamanhoDic)) {
                        marcadoComoErro = true;
                        if (totalErros < maxErros) {
                            errosEncontrados[totalErros++] = limpa;
                        }
                    }
                }

                if (marcadoComoErro) {
                    textoMarcado += "[ERRO: " + palavraAtual + "]";
                } else {
                    textoMarcado += palavraAtual;
                }

                palavraAtual = "";
            }

            if (i < texto.length()) {
                textoMarcado += texto[i];
            }
        }
    }

    return totalErros;
}






int main() {
    const int MAX_PALAVRAS = 300000;
    const int MAX_ERROS = 500;

    // Alocacao dinamica para suportar as ~30 000 palavras sem estourar a stack
    std::string* dicionario = new std::string[MAX_PALAVRAS];
    std::string errosEncontrados[MAX_ERROS];

    // 1. Teste de abertura e carregamento do ficheiro
    std::string nomeArquivo = "br-sem-acentos.txt";
    std::cout << "A carregar dicionario...\n";
    int totalPalavras = carregarDicionario(nomeArquivo, dicionario, MAX_PALAVRAS);

    if (totalPalavras == 0) {
        std::cerr << "ERRO: Nao foi possivel abrir '" << nomeArquivo << "'.\n";
        std::cerr << "Verifique se o ficheiro esta na mesma pasta do executavel.\n";
        delete[] dicionario;
        return 1;
    }

    std::cout << "Sucesso! Total de palavras carregadas: " << totalPalavras << "\n";
    std::cout << "Primeira palavra: " << dicionario[0] << " | Ultima palavra: " << dicionario[totalPalavras - 1] << "\n\n";

    // 2. Teste direto da busca binaria (palavraExiste)
    std::cout << "--- Teste de Busca Direta ---\n";
    std::string testesBusca[] = {"abacate", "coracao", "palavraquenaoexiste", "zoologico"};
    for (int i = 0; i < 4; ++i) {
        bool existe = palavraExiste(testesBusca[i], dicionario, totalPalavras);
        std::cout << "Palavra '" << testesBusca[i] << "': " << (existe ? "ENCONTRADA" : "NAO ENCONTRADA") << "\n";
    }
    std::cout << "\n";

    // 3. Teste completo de verificacao de texto (acentos, pontuacao, maiusculas e erros)
    std::string textoTeste = 
        "Ontem, o Abel comeu um abacate maduro no almoco e sentiu uma emocao enorme!\n"
        "Mas ele escreveu errrado algumas palavrras de proposito para testar o corretor.";

    std::string textoMarcado;
    int qtdErros = verificarErros(
        textoTeste,
        dicionario,
        totalPalavras,
        errosEncontrados,
        MAX_ERROS,
        textoMarcado
    );

    std::cout << "--- Teste de Verificacao de Texto ---\n";
    std::cout << "Texto Original:\n" << textoTeste << "\n\n";
    std::cout << "Texto Marcado:\n" << textoMarcado << "\n\n";
    std::cout << "Total de erros encontrados: " << qtdErros << "\n";

    for (int i = 0; i < qtdErros; ++i) {
        std::cout << "  " << (i + 1) << ". " << errosEncontrados[i] << "\n";
    }

    // Liberta a memoria alocada
    delete[] dicionario;
    return 0;
}