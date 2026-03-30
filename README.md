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

No PowerShell, rode:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

O script:

- encontra o `gcc` automaticamente
- usa `C:\msys64\mingw64\bin\gcc.exe` como fallback quando ele nao estiver no `PATH`
- adiciona `C:\msys64\mingw64\bin` ao `PATH` da sessao quando necessario
- ajusta `TEMP/TMP` para `.\output\tmp`, o que evita falhas de compilacao em alguns ambientes
- gera o executavel `.\main.exe`

Se quiser compilar manualmente, primeiro garanta que o `gcc` do MSYS2/MinGW esteja visivel na sessao:

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
```

Depois execute:

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
gcc .\main.c .\utilitarios.c .\lista_espera.c .\fila_compradores.c .\pilha_arquivados.c .\sistema.c -o .\main.exe

```

## Execucao

```powershell
.\main.exe
```
