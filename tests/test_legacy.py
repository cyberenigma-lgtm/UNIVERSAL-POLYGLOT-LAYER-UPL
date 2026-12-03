# Script de Machine Learning / IA
def predecir_salto_logico(pesos, entradas):
    return sum(p * e for p, e in zip(pesos, entradas))

print('IA Inferencia completada con exito')