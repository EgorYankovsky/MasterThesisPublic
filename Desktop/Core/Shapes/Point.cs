using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class Point : IShape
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

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Points;

    public float[] GetVertices() => _vertices;
}