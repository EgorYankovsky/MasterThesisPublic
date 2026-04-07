using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class Polygon : IShape
{
    private readonly float[] _vertices;

    private Polygon(float[] vertices)
    {
        _vertices = vertices;
    }

    public static Polygon Create(float[] vertices)
    {
        return new Polygon(vertices);
    }

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Polygon;

    public float[] GetVertices() => _vertices;
}