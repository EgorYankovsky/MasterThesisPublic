using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Primitives;

public class Point : IPrimitive
{
    private const int _coordinatesAmount = 3; 

    private readonly float[] _vertices;

    private Point(float[] vertices)
    {
        _vertices = vertices;
    }

    public static Point Create(float[] vertices)
    {
        if (vertices.Length != _coordinatesAmount) return new Point([]);
        return new Point(vertices);
    }

    public uint[] GetIndexes() => [];

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Points;

    public float[] GetVertices() => _vertices;
}