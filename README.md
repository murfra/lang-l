# Linguagem ℒ
Este projeto visa implementar a linguagem ℒ (L) apresentada no livro Computability, complexity, and languages de Martin Davis.

- **Implementado por:** Murilo Fragoso (Matrícula: 570701)
- **Link do Repositório (GitHub):** [Repositório Lang-L](https://github.com/murfra/lang-l)
- **Link do Vídeo Explicativo:**
    - [Vídeo - 10 minutos](https://drive.google.com/file/d/1m7Y9aSlyOqPG8aD7oJ0yESlgS4LNii-t/view?usp=drive_link)
    - [Vídeo Original - +10 minutos](https://drive.google.com/file/d/1x77zM7upEedoCQxz9NTlUaRfuN4YoKo5/view?usp=drive_link)

# Como Executar
**Atenção**: Antes de compilar o programa, é necessário definir em `src/main.cpp`, na constante `FILE_PATH` (que por padrão é vazia), o caminho do arquivo do programa escrito em ℒ.

Caso não defina o local do arquivo, ao executar com:
```sh
$ ./interpreter [-v] [X1] [X2] [X...]
```
O programa irá esperar por uma entrada, sendo necessário forçar a parada com `CTRL+C`.

Você também pode executar utilizando o operador de redirecionamento `<` (caso não queira editar o arquivo `main.cpp`):
```sh
$ ./interpreter [-v] [X1] [X2] [X...] < filename
```
Onde `filename` é o arquivo onde está escrito as instruções da linguagem ℒ.

## Opções
- `-v` : mostra as snapshots da execução do programa escrito em ℒ (opcional).
- `Xi` : valor de entrada não negativo para a variável `Xi` (valores em ponto flutuante são convertidos para inteiro). O valor de cada uma é dado de acordo com a ordem dos parâmetros (opcional).

# Compilando
Na pasta raiz do projeto execute:
```sh
$ make
```
Isso gerará um binário executável. Basta executá-lo seguindo as instruções em [Como Executar](#como-executar).

# Arquivos Aceitos
Arquivos de texto com qualquer extensão são aceitos contanto que estejam de acordo com as seguintes regras:
1. Toda variável local ou de entrada deve ter pelo menos um número de identificação. Ou seja, não são aceitos variáveis como `X` e `Z`, apenas `X1`, `X2`, `Z1`, `Z2`, etc.
2. Os rótulos (*labels*) são definidos como `[L]` no início da linha rotulada (aqui `L` é uma `string`). 
3. Comentários são feitos por linha e começam com `;`. Tudo após isso é ignorado. 
4. A instrução está em um desses 4 formatos (considere `i` um número positivo):
    * `Vi <- Vi`
    * `Vi <- Vi + 1`
    * `Vi <- Vi - 1`
    * `IF Vi != 0 GOTO L`
5. Não há macros.

# Testando a Implementação
Arquivos de teste podem ser encontrados no diretório [Test Files](./Test%20Files/).

## `std::vector` vs. `std::unordered_map`
Comparação entre as duas estruturas na busca de uma instrução com label `L`.

Ambos executaram no programa compilado com a flag `-O2`.

### `std::vector` (com `-v`)

|                   | x1 + x2     | x1 * x2   |
|-------------------|-------------|-----------|
| Entrada           | 1000 + 1000 | 100 * 100 |
| Tempo de Execução | ~7 seg      | ~4 min    |
| Saída             | 2000        | 10000     |

### `std::vector` (sem `-v`)
|                   | x1 + x2     | x1 * x2   |
|-------------------|-------------|-----------|
| Entrada           | 1000 + 1000 | 100 * 100 |
| Tempo de Execução | ~1 seg      | ~9 seg    |
| Saída             | 2000        | 10000     |

### `std::unordered_map` (com `-v`)
|                   | x1 + x2     | x1 * x2   |
|-------------------|-------------|-----------|
| Entrada           | 1000 + 1000 | 100 * 100 |
| Tempo de Execução | ~7 seg      | ~2 min    |
| Saída             | 2000        | 10000     |

### `std::unordered_map` (sem `-v`)
|                   | x1 + x2     | x1 * x2   |
|-------------------|-------------|-----------|
| Entrada           | 1000 + 1000 | 100 * 100 |
| Tempo de Execução | 1 ms        | 7 ms      |
| Saída             | 2000        | 10000     |
