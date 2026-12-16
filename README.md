# Auto Decoration (Geode)

Mod para Geometry Dash que genera decoraciones automaticas dentro del editor.

## Estilos
- **Patron:** repite objetos en rejilla.
- **Marco:** dibuja un borde alrededor del area.
- **Estrellas:** esparce objetos al azar con tamano y rotacion aleatorios (usa semilla fija).
- **Degradado:** objetos que se van haciendo mas pequenos de izquierda a derecha.
- **Columnas:** una columna vertical por objeto, alternando IDs.
- **Onda:** objetos siguiendo una curva senoidal.

## Compilar
1. Instala el SDK de Geode y define la variable de entorno `GEODE_SDK`.
2. `cmake -B build && cmake --build build`

## Pendiente de verificar
- Firma de `LevelEditorLayer::createObject` en geode-sdk/bindings.
- IDs de los objetos de decoracion (`ids` en `makeParams`).
- Version de Geometry Dash en `mod.json`.
- Area: ahora es fija; la idea es usar la region visible o seleccionada.
