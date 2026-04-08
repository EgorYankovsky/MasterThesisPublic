using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Primitives;

public class Triangle : IPrimitive
{
    private const int _coordinatesAmount = 9; 

    private readonly float[] _vertices;

    private Triangle(float[] vertices)
    {
        _vertices = vertices;
    }

    public static Triangle Create(float[] vertices)
    {
        if (vertices.Length != _coordinatesAmount) return new Triangle([]);
        return new Triangle(vertices);
    }

    public uint[] GetIndexes() => [0, 1, 2];

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Triangles;

    public float[] GetVertices() => _vertices;
}