# TODO

Open threads in this library. Completed items are kept rather than deleted — they record what
has been worked through.

---

## Modules

Modules that currently contain only a console-log placeholder. Their test files are
placeholders too, and become real tests once the module is implemented.

*Systems of Equations*

- [ ] **Gaussian Elimination / Solver**: [Linear_Systems.cppm](01_Systems_of_Equations/Linear_Systems.cppm)

*Geometry*

- [ ] **Triangle Meshes** — indexed vertex/index buffers, closed-mesh validation: [Triangle_Meshes.cppm](05_Geometry/Triangle_Meshes.cppm)
- [x] **Normal Vectors** — face normal via cross product, inverse-transpose transform: [Normal_Vectors.cppm](05_Geometry/Normal_Vectors.cppm)
- [x] **Lines and Rays** — point-to-line and skew/parallel line distances: [Lines_and_Rays.cppm](05_Geometry/Lines_and_Rays.cppm)
- [ ] **Planes** — parametric plane, implicit plane dot product, 4D plane vector: [Planes.cppm](05_Geometry/Planes.cppm)
- [ ] **Distance Between a Point and a Plane** — normalization, signed distance evaluation: [Distance_Point_and_Plane.cppm](05_Geometry/Distance_Point_and_Plane.cppm)
- [ ] **Reflection Through a Plane** — closest point, reflected point, $4 \times 4$ matrix: [Reflection_Through_Plane.cppm](05_Geometry/Reflection_Through_Plane.cppm)
- [ ] **Intersection of a Line and a Plane** — parameter $t$, intersection point, parallel guard, ray $t \ge 0$ test: [Intersection_Line_and_Plane.cppm](05_Geometry/Intersection_Line_and_Plane.cppm)
- [ ] **Intersection of Three Planes** — scalar triple product determinant, cross-product solution, singular handling: [Intersection_Three_Planes.cppm](05_Geometry/Intersection_Three_Planes.cppm)
- [ ] **Intersection of Two Planes** — direction cross product, point solution, parallel and coincident guards: [Intersection_Two_Planes.cppm](05_Geometry/Intersection_Two_Planes.cppm)
- [ ] **Transforming Planes** — adjugate construction, transform via $\mathrm{adj}(\mathbf{H})$, determinant sign correction: [Transforming_Planes.cppm](05_Geometry/Transforming_Planes.cppm)

---

## Elsewhere

The notes these modules implement, and their outstanding solution derivations, are tracked in
[linear-algebra-notes](https://github.com/alessandrogpz/linear-algebra-notes/blob/main/TODO.md).

---

## Conventions

* Add the entry when the placeholder is created, not later.
* Keep completed items checked rather than deleting them.
