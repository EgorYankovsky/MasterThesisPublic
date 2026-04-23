using System.Diagnostics;
using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using Desktop.Core.Shaders;

namespace Desktop.Core.Shapes;

public class GroundRock : Shape
{
    private readonly List<IPrimitive> _primitives;

    private GroundRock(List<IPrimitive> primitives, IShader shader) : base(shader)
    {
        _primitives = primitives;
    }

    /// <summary>
    /// Ground rock static fabric.
    /// </summary>
    /// <param name="shader">Used shader.</param>
    /// <param name="vert">Collection of floats size of 6: [x0, y0, z0, x1, y1, z1].</param>
    /// <returns>Created shape.</returns>
    public static IShape Create(IShader shader, float[] vert)
    {
        List<IPrimitive> primitives = [];
        if (vert.Length != 6 || vert[0] >= vert[3] || vert[1] >= vert[4] || vert[2] >= vert[5])
        {
            Console.WriteLine("Failed to create GroundRock. Returned empty shape.");
            return new NullShape(new NullShader());
        }

        // XY0.
        primitives.Add(Quad.Create([vert[0], vert[1], vert[2], 
                                    vert[3], vert[1], vert[2],
                                    vert[3], vert[4], vert[2],
                                    vert[0], vert[4], vert[2]]));

        // XY1.
        primitives.Add(Quad.Create([vert[0], vert[1], vert[5], 
                                    vert[3], vert[1], vert[5],
                                    vert[3], vert[4], vert[5],
                                    vert[0], vert[4], vert[5]]));

        // X0Z.
        primitives.Add(Quad.Create([vert[0], vert[1], vert[2], 
                                    vert[3], vert[1], vert[2],
                                    vert[3], vert[1], vert[5],
                                    vert[0], vert[1], vert[5]]));


        // X1Z.
        primitives.Add(Quad.Create([vert[0], vert[4], vert[2], 
                                    vert[3], vert[4], vert[2],
                                    vert[3], vert[4], vert[5],
                                    vert[0], vert[4], vert[5]]));

        // 0YZ.
        primitives.Add(Quad.Create([vert[0], vert[1], vert[2], 
                                    vert[0], vert[4], vert[2],
                                    vert[0], vert[4], vert[5],
                                    vert[0], vert[1], vert[5]]));


        // 1YZ.
        primitives.Add(Quad.Create([vert[3], vert[1], vert[2], 
                                    vert[3], vert[4], vert[2],
                                    vert[3], vert[4], vert[5],
                                    vert[3], vert[1], vert[5]]));

        return new GroundRock(primitives, shader);
    }

    public override uint[] GetIndexes()
    {
        uint index = 0;
        List<uint> indeces = [];
        foreach (var primitive in _primitives)
        {
            Array.ForEach(primitive.GetIndexes(), item => indeces.Add(item + index));
            index = indeces.Max() + 1;
        }
        return [..indeces];
    }

    public override float[] GetVertices()
    {
        List<float> vertex = [];
        foreach (var primitive in _primitives)
        {
            vertex.AddRange(primitive.GetVertices());
        }
        return [..vertex];
    }

    public override void Ready()
    {
        vertices = GetVertices();
        indices = GetIndexes();
        base.Ready();
    }

    /*
    public void Render()
    {
        _shader.Use();
        throw new NotImplementedException();
    }

    public int ShaderHandler()
    {
        throw new NotImplementedException();
    }

    public void Unload()
    {
        throw new NotImplementedException();
    }

    public void UseShader()
    {
        throw new NotImplementedException();
    }

    public void UseShader(int vao, int vbo)
    {
        throw new NotImplementedException();
    }
    */
}