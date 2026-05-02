# Documentação do Parsing - Fase 4

Para suportar as novas funcionalidades de iluminação e texturização, o sistema de parsing foi expandido para ler as novas tags e atributos especificados no XML da Fase 4.

## 1. Iluminação (`Engine.cpp`)

O parsing das luzes ocorre no nível da "raiz" do mundo, dentro da tag `<lights>`.

### Estrutura Suportada:
- **Tipo de Luz**: Atributo `type` (`point`, `directional`, `spotlight`).
- **Posição**: Atributos `posx/posy/posz` (ou `posX/posY/posZ`). Usado para luzes pontuais e focais.
- **Direção**: Atributos `dirx/diry/dirz` (ou `dirX/dirY/dirZ`). Usado para luzes direcionais e focais.
- **Cutoff**: Atributo `cutoff`. Usado exclusivamente para `spotlight`.

### Lógica de Implementação:
1. Localiza o elemento `<lights>` no root do XML.
2. Itera sobre cada filho `<light>`.
3. Identifica o tipo e lê apenas os atributos relevantes para esse tipo.
4. **Nota**: O código atual extrai os valores e contém comentários indicando onde deverão ser armazenados quando as classes de iluminação forem reintroduzidas.

## 2. Modelos: Materiais e Texturas (`Group.cpp`)

Dentro de cada `<model>`, o parser agora procura por propriedades visuais.

### Texturas:
- Tag: `<texture file="nome.jpg" />`.
- O parser extrai o nome do ficheiro e valida a sua existência potencial nos assets.

### Cores/Materiais:
- Tag: `<color>`.
- **Componentes**: Procura pelas sub-tags `<diffuse>`, `<ambient>`, `<specular>`, e `<emissive>`.
- **Atributos**: Lê `R`, `G`, `B` para cada componente.
- **Normalização**: Os valores de cor lidos (0-255) são automaticamente divididos por 255.0f para o formato standard do OpenGL (0.0 a 1.0).
- **Shininess**: Lê a sub-tag `<shininess value="X" />`.

### Lógica de Implementação:
- A leitura é feita dentro do construtor de `Group` enquanto se processam os modelos.
- Foram adicionados blocos condicionais que verificam a existência destas tags opcionais.
- Atualmente, os valores são calculados e estão prontos em variáveis locais comentadas, aguardando a estrutura final de armazenamento.
