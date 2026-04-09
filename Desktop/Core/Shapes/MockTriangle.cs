using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class MockTriangle : Shape
{
    private readonly IPrimitive _triangle;

    private MockTriangle(IPrimitive triangle, IShader shader) : base(shader)
    {
        _triangle = triangle;
    }

    public static MockTriangle Create(IShader shader, float[] vert)
    {
        return new MockTriangle(Triangle.Create(vert), shader);
    }

    public override uint[] GetIndexes() => _triangle.GetIndexes();

    public override float[] GetVertices() => _triangle.GetVertices();

    public override void Ready()
    {
        uint index = 0;
        List<float> verticesList = [];
        List<uint> indexesList = [];

        // Foreach here for not mocks.
        var shapeVrts = _triangle.GetVertices();
        var shapeIndc = _triangle.GetIndexes();
        verticesList.AddRange(shapeVrts);
        Array.ForEach(shapeIndc, item => indexesList.Add(index + item));
        index = indexesList.Max() + 1;

        vertices = [.. verticesList];
        indices = [.. indexesList];

        base.Ready();
    }
}