#include "balanced.h"
#include "stack.h"

bool parentesis_balanceados(const std::string& texto) {
    Stack<char> abiertos;
    for (char caracter : texto) {
        if (caracter == '(' || caracter == '[' || caracter == '{') {
            abiertos.push(caracter);
        } else if (caracter == ')' || caracter == ']' || caracter == '}') {
            // Cada cierre debe corresponder al ultimo caracter abierto.
            if (abiertos.empty() ||
                (caracter == ')' && abiertos.top() != '(') ||
                (caracter == ']' && abiertos.top() != '[') ||
                (caracter == '}' && abiertos.top() != '{')) {
                return false;
            }
            abiertos.pop();
        }
    }
    // No deben quedar caracteres abiertos sin pareja.
    return abiertos.empty();
}
