using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Primitives;

public class Quad : IPrimitive
{
    private const int _coordinatesAmount = 12; 

    private readonly float[] _vertices;

    private Quad(float[] vertices)
    {
        _vertices = vertices;
    }

    public static Quad Create(float[] vertices)
    {
        if (vertices.Length != _coordinatesAmount) return new Quad([]);
        return new Quad(vertices);
    }

    public uint[] GetIndexes() => [0, 1, 3, 
                                   1, 2, 3];

    public PrimitiveType GetPrimitiveType() => PrimitiveType.Lines;

    public float[] GetVertices() => _vertices;
}