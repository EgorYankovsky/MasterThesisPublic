using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class Triangle : IShape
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

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Triangles;

    public float[] GetVertices() => _vertices;
}