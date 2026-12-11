# Evidências M11
Dupla: Camila dos Santos Soares e Lívia Karolina | Commit: "Entrega M11" (repositório Projeto-AED) | Ambiente: Linux, GCC 13.3

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| make test | aprovação | M01–M11, próprios, gerais e integração passaram, sem avisos | aprovado | docs/evidencias/funcionais.txt |
| make test_missoes | aprovação | M01–M11 passaram | aprovado | docs/evidencias/funcionais.txt |
| make test_m11 | aprovação | "M11: integracao aprovada" | aprovado | docs/evidencias/funcionais.txt |
| make test_m11_san | sem diagnósticos | passou com LeakSanitizer ativo, sem diagnósticos | aprovado | docs/evidencias/sanitizadores.txt |
| duas execuções | biblioteca recuperada | a 2ª execução carregou `data/biblioteca.txt` com os mesmos campos e ordem; player vazio | aprovado | docs/evidencias/sistema.txt |
| arquivo inválido | sessão preservada | "Carga falhou; sessao preservada."; atual continuou C e a biblioteca A, B, C | aprovado | docs/evidencias/sistema.txt |
| teste próprio | limites do formato M10: INT_MIN/INT_MAX, título de 79 e 80 bytes, CR isolado, espaços, campo vazio, destino inválido; arquivo existente preservado ao salvar dados inválidos | passou ("M10/M11 proprios: OK") | aprovado | tests/test_m10_m11_proprios.c |

## Defeitos e correções
- `musica_criar` trunca títulos longos: a carga valida cada campo antes de criar a música, para rejeitar (e não truncar) campos com mais de 79 bytes.
- Atualizamos as dependências de `persistencia.c` no `Makefile` e incluímos a compilação direta com GCC no README.
- Entradas longas no menu deixavam o resto da linha para a próxima pergunta: a leitura descarta o restante da linha.

## Limitações e pendências
- Erro de E/S durante a escrita pode deixar o arquivo parcial; não há substituição atômica.
- Os testes não injetam falha de `malloc` na carga nem falha tardia de escrita.
- Tamanho dos textos contado em bytes, não em caracteres.
- Sair sem carregar a biblioteca grava uma biblioteca vazia no destino de saída.
- Detalhes em docs/relatorio-testes.md.

## Roteiro de demonstração M12
1. Cadastrar A, B e C pela opção 1 e listar (posições 1, 2, 3).
2. Executar o cenário obrigatório pelo menu: reproduzir A, enfileirar B e C, próximo, anterior, avançar.
3. Carregar `data/invalido.txt` (duração inválida) e mostrar que a sessão continua igual.
4. Salvar e sair (opção 0).
5. Abrir de novo, carregar `data/biblioteca.txt` e mostrar A, B e C recuperadas, com o player vazio.
