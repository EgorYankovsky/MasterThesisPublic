using System.Diagnostics;
using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using Desktop.Core.Shaders;

namespace Desktop.Core.Shapes;

public class GroundRock : IShape
{
    private readonly List<IPrimitive> _primitives;

    private IShader _shader;

    private GroundRock(List<IPrimitive> primitives, IShader shader)
    {
        _primitives = primitives;
        _shader = shader;
    }

    public static GroundRock Create(IShader shader, float[] vert)
    {
        List<IPrimitive> primitives = [];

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


    /// <summary>
    /// GroundRock builder.
    /// </summary>
    /// <param name="vertexSource">Path to vertex shader.</param>
    /// <param name="fragmentSource">Path to fragment shader.</param>
    /// <param name="vert">Vertices presented as [x0, y0, z0, x1, y1, z1].</param>
    /// <returns></returns>
    [Obsolete("Use constructor with shader instead.")]
    public static GroundRock Create(string vertexSource, string fragmentSource, float[] vert)
    {
        List<IPrimitive> primitives = [];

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

        IShader shader = null;

        //if (File.Exists(vertexSource) && File.Exists(fragmentSource))
        //{
        //    shader = new Shader(vertexSource, fragmentSource);
        //}
        //else
        //{
        //    Console.WriteLine("Failed to parse vertex source shader. Set default shader.");
        //    //! Implement logic for default shader.
        //    shader = new Shader(vertexSource, fragmentSource);
        //}
        return new GroundRock(primitives, shader);
    }


    public void BindShader(IShader shader) => _shader = shader;

    public uint[] GetIndexes()
    {
        throw new NotImplementedException();
    }

    public float[] GetVertices()
    {
        throw new NotImplementedException();
    }

    public void Ready()
    {
        throw new NotImplementedException();
    }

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
}