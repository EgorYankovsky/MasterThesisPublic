using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Primitives;

public class Line : IPrimitive
{
    private const int _coordinatesAmount = 6; 

    private readonly float[] _vertices;

    private Line(float[] vertices)
    {
        _vertices = vertices;
    }

    public static Line Create(float[] vertices)
    {
        if (vertices.Length != _coordinatesAmount) return new Line([]);
        return new Line(vertices);
    }

    public uint[] GetIndexes() => [];

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Lines;

    public float[] GetVertices() => _vertices;
}