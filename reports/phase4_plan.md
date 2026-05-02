# Planeamento de Implementação - Fase 4

A Fase 4 introduz iluminação e texturização. Este plano detalha os passos necessários para integrar estas funcionalidades usando chamadas diretas do OpenGL.

## 1. Parser XML (Concluído)
O sistema de parsing já foi atualizado para extrair:
- Luzes (tipo, posição, direção, cutoff).
- Materiais (cores diffuse, ambient, specular, emissive e brilho).
- Texturas (caminho dos ficheiros).

## 2. Configuração de Iluminação (OpenGL)
A implementação deve seguir os padrões de iluminação clássica do OpenGL:

### Inicialização
- Habilitar iluminação global: `glEnable(GL_LIGHTING)`.
- Ativar fontes de luz individuais: `glEnable(GL_LIGHT0)` até `GL_LIGHT7`.
- Definir cores padrão (Ambient, Diffuse, Specular) uma única vez no início ou quando mudarem.

### Renderização (Frame-by-Frame)
- **Posicionamento**: As luzes devem ser posicionadas em cada frame dentro da função de render, pois são afetadas pelas transformações geométricas atuais.
  ```cpp
  float pos[4] = {x, y, z, w}; // w=0 para direcional, w=1 para pontual
  glLightfv(GL_LIGHT0, GL_POSITION, pos);
  ```

## 3. Gestão de Materiais
Antes de desenhar cada modelo, as suas propriedades de material devem ser aplicadas:
- `glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, cor)`.
- `glMaterialfv(GL_FRONT, GL_SPECULAR, cor_spec)`.
- `glMaterialf(GL_FRONT, GL_SHININESS, valor)`.

## 4. Geração de Geometria (Gerador)
O gerador de ficheiros `.3d` deve ser atualizado para incluir normais e coordenadas UV.

### Cálculo de Normais:
- **Esfera**: Vetor unitário na mesma direção do vértice (do centro para fora).
- **Cilindro (Lado)**: Normal horizontal $(\sin \alpha, 0, \cos \alpha)$.
- **Cilindro (Tampas)**: Normal vertical $(0, 1, 0)$ ou $(0, -1, 0)$.
- **Duplicação**: Vértices que partilham a mesma posição mas pertencem a superfícies diferentes (ex: lateral vs tampa do cilindro) devem ser duplicados para terem normais distintas.

## 5. Estrutura dos VBOs
A ordem dos arrays no motor deve ser consistente:
1. Posições ($x, y, z$)
2. Normais ($nx, ny, nz$)
3. Coordenadas de Textura ($u, v$)

O formato final de cada vértice no ficheiro será: `pos_x pos_y pos_z norm_x norm_y norm_z tex_u tex_v`.

## 6. Texturas
- Integrar uma biblioteca (DevIL ou stb_image) para carregar ficheiros `.jpg` e `.png`.
- Gerar IDs de textura com `glGenTextures`.
- Bind e configuração de parâmetros de filtro (`GL_LINEAR`, etc.).
