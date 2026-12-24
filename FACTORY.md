# Primitive Factory

La `PrimitiveFactory` applique un **Factory Method** simple : le code qui rend la scène demande une primitive sans connaître sa classe concrète.

- `main.cpp` demande une sphère, un plan, un cone ou un cylindre à la factory.
- La factory retourne un pointeur vers l'interface `IPrimitive`.
- Le rendu appelle ensuite `hits()`, `getLastT()`, `getNormal()` et `getColor()` sans dépendre du type exact.

Résultat : le code de rendu reste découplé des classes `Sphere`, `Plane`, `Cone` et `Cylinder`.
