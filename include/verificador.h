#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include "grafo.h"
#include "solucao.h"
#include <string>

// Recalcula o número de folhas e valida conectividade, aciclicidade e subgrafo
bool verifica(const Grafo& g, const Solucao& sol, std::string& motivoErro);

#endif // VERIFICADOR_H
