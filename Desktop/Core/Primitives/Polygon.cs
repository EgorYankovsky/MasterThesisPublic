using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Primitives;

public class Polygon : IPrimitive
{
    private readonly float[] _vertices;
    private readonly uint[] _indexes;

    private Polygon(float[] vertices, uint[] indexes)
    {
        _vertices = vertices;
        _indexes = indexes;
    }

    public static Polygon Create(float[] vertices, uint[] indexes)
    {
        return new Polygon(vertices, indexes);
    }

    public uint[] GetIndexes() => _indexes;

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Polygon;

    public float[] GetVertices() => _vertices;
}