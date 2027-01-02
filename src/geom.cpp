#include "geom.h"

namespace Game {

void addVertex(ArrayList<float>& vertices, Vec3 v) {
    vertices.push(v.x);
    vertices.push(v.y);
    vertices.push(v.z);
}

void addTri(ArrayList<float>& vertices, Vec3 a, Vec3 b, Vec3 c) {
    addVertex(vertices, a);
    addVertex(vertices, b);
    addVertex(vertices, c);
}

void addQuad(ArrayList<float>& vertices, Vec3 a, Vec3 b, Vec3 c, Vec3 d) {
    addTri(vertices, a, b, c);
    addTri(vertices, b, d, c);
}

void addBox(ArrayList<float>& vertices, Vec3 center, Vec3 halfSize) {
    float x0 = center.x - halfSize.x;
    float x1 = center.x + halfSize.x;
    float y0 = center.y - halfSize.y;
    float y1 = center.y + halfSize.y;
    float z0 = center.z - halfSize.z;
    float z1 = center.z + halfSize.z;

    addQuad(vertices, {x0, y0, z1}, {x1, y0, z1}, {x0, y1, z1}, {x1, y1, z1}); // front
    addQuad(vertices, {x1, y0, z0}, {x0, y0, z0}, {x1, y1, z0}, {x0, y1, z0}); // back
    addQuad(vertices, {x0, y0, z0}, {x0, y0, z1}, {x0, y1, z0}, {x0, y1, z1}); // left
    addQuad(vertices, {x1, y0, z1}, {x1, y0, z0}, {x1, y1, z1}, {x1, y1, z0}); // right
    addQuad(vertices, {x0, y1, z1}, {x1, y1, z1}, {x0, y1, z0}, {x1, y1, z0}); // top
    addQuad(vertices, {x0, y0, z0}, {x1, y0, z0}, {x0, y0, z1}, {x1, y0, z1}); // bot
}

}
