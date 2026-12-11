"""Testa o executavel real em processos separados. Executar da raiz do projeto."""
from pathlib import Path
import subprocess
import os
import tempfile

app = Path('build/miniplayer.exe' if os.name == 'nt' else 'build/miniplayer').resolve()
with tempfile.TemporaryDirectory(dir='build') as pasta:
    arquivo = str(Path(pasta) / 'biblioteca.txt')
    invalido = Path(pasta) / 'invalido.txt'
    invalido.write_text('1;A;B;duracao_invalida\n')
    def executar(entrada):
        p = subprocess.run([str(app), arquivo], input=entrada, text=True,
                           capture_output=True, timeout=10)
        assert p.returncode == 0, (p.stdout, p.stderr)
        assert not p.stderr, p.stderr
        return p.stdout
    comandos = ('1\n1\nA\nArtista A\n10\n1\n2\nB\nArtista B\n20\n'
                '1\n3\nC\nArtista C\n30\n4\n1\n6\n2\n6\n3\n8\n5\n'
                '9\n5\n7\n10\n5\n9\n8\n5\n10\n7\n'
                f'11\n{invalido}\n5\n2\n0\n')
    primeira = executar(comandos)
    assert 'Atual: B' in primeira and 'Atual: A' in primeira and 'Proxima: C' in primeira
    assert 'Carga falhou; sessao preservada.' in primeira
    assert 'Atual: C' in primeira.split('Carga falhou; sessao preservada.')[1]
    esperado = '1;A;Artista A;10\n2;B;Artista B;20\n3;C;Artista C;30\n'
    assert Path(arquivo).read_text() == esperado
    segunda = executar(f'11\n{arquivo}\n2\n5\n7\n9\n10\n0\n')
    assert '3: id=3 | C | Artista C | 30 s' in segunda
    assert 'Atual: (vazia)' in segunda and 'Proxima: (vazia)' in segunda
    assert Path(arquivo).read_text() == esperado
    terceira = executar(f'11\n{arquivo}\n1\n1\nDuplicada\nOutro\n0\n3\n4\n'
                        '4\n4\n5\nabc\n999\n' + 'x'*600 + '\n2\n0\n')
    assert '4: id=1 | Duplicada | Outro | 0 s' in terceira
    assert 'Atual: Duplicada' in terceira and 'Entrada invalida.' in terceira
    print('Execucao 1: A/B/C, navegacao, arquivo invalido e salvamento: OK')
    print('Execucao 2: campos e ordem recuperados, player vazio: OK')
    print('Execucao 3: IDs duplicados por posicao e entradas invalidas: OK')
