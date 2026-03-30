# Sistema de Controle de Captacao de Clientes

Implementacao em C do trabalho pratico de Estrutura de Dados I.

## Estruturas escolhidas

- `Lista duplamente encadeada` para clientes aguardando contato.
Permite navegar para o proximo e para o anterior durante o atendimento, alem de facilitar a remocao do cliente atual.

- `Fila` para clientes que compraram o produto.
Atende ao requisito de processar primeiro quem comprou primeiro.

- `Pilha` para clientes arquivados.
Mantem uma terceira estrutura distinta e organiza os contatos arquivados de forma simples.

## Funcionalidades

- Cadastro de cliente potencial com nome, telefone, email e data de captacao
- Atendimento do cliente mais antigo primeiro
- Navegacao para proximo e anterior na lista de espera
- Busca exata por nome
- Finalizacao do atendimento com destino para fila de compradores, pilha de arquivados ou exclusao
- Relatorio com quantidade de clientes aguardando contato
- Relatorio com lista de clientes aguardando contato e dias desde a captacao
- Relatorios extras para compradores e arquivados

## Compilacao
Garanta que o gcc será encontrado:

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
```

Depois execute:

```powershell
gcc .\main.c .\utilitarios.c .\lista_espera.c .\fila_compradores.c .\pilha_arquivados.c .\sistema.c -o .\main.exe
```

## Execucao

```powershell
.\main.exe
```
