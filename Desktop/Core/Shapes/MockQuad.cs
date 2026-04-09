using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class MockQuad : Shape
{
    private readonly IPrimitive _quad;

    private MockQuad(IPrimitive quad, IShader shader) : base(shader)
    {
        _quad = quad;
    }

    public static MockQuad Create(IShader shader, float[] vert)
    {
        return new MockQuad(Quad.Create(vert), shader);
    }

    public override uint[] GetIndexes() => _quad.GetIndexes();

    public override float[] GetVertices() => _quad.GetVertices();

    public override void Ready()
    {
        uint index = 0;
        List<float> verticesList = [];
        List<uint> indexesList = [];

        // Foreach here for not mocks.
        var shapeVrts = _quad.GetVertices();
        var shapeIndc = _quad.GetIndexes();
        verticesList.AddRange(shapeVrts);
        Array.ForEach(shapeIndc, item => indexesList.Add(index + item));
        index = indexesList.Max() + 1;

        vertices = [.. verticesList];
        indices = [.. indexesList];

        base.Ready();
    }
}