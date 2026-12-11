/*============================================================================*/
/* ICSF13 - 2026-2 - TRABALHO 3                                               */
/*----------------------------------------------------------------------------*/
/* Diego Soares                                                               */
/* Vinicius Hirai                                                             */
/* Bernardo Nogueira                                                          */
/*============================================================================*/

#include <stdlib.h>
#include "trabalho3.h"

#define LIMITE 23
#define BRANCO 255

/* Zera os pixels das extremidades da imagem para evitar que objetos
   encostados na borda prejudiquem a identificacao das regioes. */
void zeraBorda(Imagem3C* img)
{
    int i, j, k, cont_esq, cont_dir;

    for (i = 0; i < img->altura; i++){
        cont_esq = 0;
        for (j = 0; j < 17; j++)
            if (img->dados[0][i][j])
                cont_esq++;

        cont_dir = 0;
        for (j = img->largura - 1; j > img->largura - 18; j--)
            if (img->dados[0][i][j])
                cont_dir++;

        // Apaga a linha inteira se tiver ruido nas duas pontas da imagem
        if (cont_esq > 3 && cont_dir > 3){
            for (k = 0; k < img->largura; k++){
                img->dados[0][i][k] = 0;
                img->dados[1][i][k] = 0;
                img->dados[2][i][k] = 0;
            }
        }
    }

    for (i = 0; i < img->altura; i++)
        img->dados[0][i][0] = 0;

    for (i = 0; i < img->largura; i++)
        img->dados[0][0][i] = 0;

    for (i = 0; i < img->altura; i++)
        img->dados[0][i][img->largura-1] = 0;

    for (i = 0; i < img->largura; i++)
        img->dados[0][img->altura-1][i] = 0;
}

/* A partir de um pixel ja identificado, percorre seus oito vizinhos.
   Os pixels brancos conectados recebem o mesmo identificador, formando
   uma unica regiao para cada objeto detectado. Repete ate nao encontrar
   novos pixels conectados. */
void marcaVeiculo(int veiculo, Imagem3C* img, int rgb)
{
    int i, j, acabou = 0;

    while(!acabou){
        acabou = 1;
        for (i = 1; i < img->altura-1; i++){
            for (j = 1; j < img->largura-1; j++){
                if(img->dados[rgb][i][j]==veiculo){
                    if (img->dados[rgb][i-1][j-1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i-1][j-1] = veiculo;
                    }

                    if (img->dados[rgb][i-1][j] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i-1][j] = veiculo;
                    }

                    if (img->dados[rgb][i-1][j+1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i-1][j+1] = veiculo;
                    }

                    if (img->dados[rgb][i][j-1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i][j-1] = veiculo;
                    }

                    if (img->dados[rgb][i][j+1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i][j+1] = veiculo;
                    }

                    if (img->dados[rgb][i+1][j-1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i+1][j-1] = veiculo;
                    }

                    if (img->dados[rgb][i+1][j] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i+1][j] = veiculo;
                    }

                    if (img->dados[rgb][i+1][j+1] == BRANCO){
                        acabou = 0;
                        img->dados[rgb][i+1][j+1] = veiculo;
                    }
                }
            }
        }
    }
}

/* Compara cada pixel da imagem capturada com o pixel correspondente do
   background. Se a diferenca media de cor superar o limite, considera
   que houve alteracao (possivel veiculo) e marca o pixel de branco;
   caso contrario, marca como preto (fundo). */
void removeFundo (Imagem3C* img, Imagem3C* bg)
{
    int i, j;
    double dif;

    for (i = 0; i < img->altura; i++){
        for (j = 0; j < img->largura; j++){
            dif = (abs(img->dados[0][i][j] - bg->dados[0][i][j]) + abs(img->dados[1][i][j] - bg->dados[1][i][j]) + abs(img->dados[2][i][j] - bg->dados[2][i][j]) ) / 3;

            if (dif > LIMITE){
                img->dados[0][i][j] = 255;
                img->dados[1][i][j] = 255;
                img->dados[2][i][j] = 255;
            }
            else{
                img->dados[0][i][j] = 0;
                img->dados[1][i][j] = 0;
                img->dados[2][i][j] = 0;
            }
        }
    }
}

/* Analisa os vizinhos horizontal e vertical de cada pixel. A maioria
   dos vizinhos define se o pixel fica preto ou branco, ajudando a
   reduzir pequenas falhas deixadas pela comparacao com o background. */
void normalizaPixeis (Imagem3C* img, int canais)
{
    int i, j, k, cont;

    for (i = 0; i < img->altura; i++){
        for (j = 0; j < img->largura; j++){
            for (k = 0; k < canais; k++){
                cont = 0;
                if (i - 1 >= 0){
                    if (img->dados[k][i-1][j] == 0)
                        cont++;
                    else
                        cont--;
                }

                if (j - 1 >= 0){
                    if (img->dados[k][i][j-1] == 0)
                        cont++;
                    else
                        cont--;
                }

                if (i + 1 < img->altura){
                    if (img->dados[k][i+1][j] == 0)
                        cont++;
                    else
                        cont--;
                }

                if (j + 1 < img->largura){
                    if(img->dados[k][i][j+1] == 0)
                        cont++;
                    else
                        cont--;
                }

                if (cont > 0)
                    img->dados[k][i][j] = 0;
                else
                    img->dados[k][i][j] = 255;
            }
        }
    }
}

/* Percorre a imagem procurando pixels brancos ainda sem identificacao.
   Ao encontrar um, atribui um numero ao objeto e chama marcaVeiculo
   para passar esse mesmo numero aos pixels conectados. */
void rotulaVeiculos (Imagem3C* img)
{
    int i, j, veiculo = 1, rgb = 0;

    for (i = 0; i < img->altura; i++){
        for (j = 0; j < img->largura; j++){
            if (img->dados[0][i][j] == 255 && img->dados[1][i][j] == 255 && img->dados[2][i][j] == 255){
                img->dados[rgb][i][j] = veiculo;
                marcaVeiculo(veiculo, img, rgb);
                veiculo++;

                // Troca de canal RGB ao atingir 255 pra nao estourar o limite do pixel
                if (veiculo == 255){
                    rgb++;
                    veiculo = 1;
                }
            }
        }
    }
}

/* Conta quantos pixels pertencem a cada identificador de objeto.
   O indice do vetor corresponde ao numero atribuido durante a rotulacao. */
void contaPixeisVeiculos (Imagem3C* img, int* contarVeiculo)
{
    int k, i, j;

    for (k = 0; k < 3; k++)
        for (i = 0; i < img->altura; i++)
            for (j = 0; j < img->largura; j++)
                contarVeiculo[k * 256 + img->dados[k][i][j]]++;
}

/* Usa a quantidade de pixels de cada objeto como estimativa de seu
   tamanho. Com base nas faixas definidas, incrementa a contagem de
   motos/carros/caminhões/ônibus. Tambem calcula o total
   de objetos que ultrapassam o minimo de pixels considerado valido. */
int classificaVeiculos (int* contarVeiculo, int contagem [N_TIPOS_DE_VEICULOS])
{
    int i, total = 0;

    // Percorre os 3 canais RGB pulando o preto e o branco de cada um
    for (i = 1; i < 768; i++){
        if (contarVeiculo[i] > 1000 && i != 255 && i != 256 && i != 511 && i != 512 && i != 767){
            // Classifica entre moto, medio, longo e longo2 pela area
            if (contarVeiculo[i] <= 2000)
                contagem[0]++;
            else if (contarVeiculo[i] <= 7000)
                contagem[1]++;
            else if (contarVeiculo[i] <= 21500)
                contagem[2]++;
            else
                contagem[3]++;

            total++;
        }
    }

    return total;
}

/* Funcao principal do processamento: zera as contagens, separa os
   elementos do background, ajusta os pixels, identifica cada regiao,
   conta seus pixels e classifica os objetos pelo tamanho. Retorna
   o total de veiculos detectados e preenche contagem por categoria. */
int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS])
{
    int i, total, *contarVeiculo;

    for (i = 0; i < N_TIPOS_DE_VEICULOS; i++)
        contagem[i] = 0;

    contarVeiculo = (int*) calloc(3 * (BRANCO + 1), sizeof(int));

    removeFundo(img, bg);

    // Roda 2 vezes para limpar pontos aleatórios
    normalizaPixeis(img, 3);
    normalizaPixeis(img, 3);

    zeraBorda(img);
    rotulaVeiculos(img);
    contaPixeisVeiculos(img, contarVeiculo);
    total = classificaVeiculos(contarVeiculo, contagem);

    free(contarVeiculo);

    return total;
}
