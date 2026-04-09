using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public class MockTriangle : IShape
{
    private readonly IPrimitive _triangle;

    private IShader _shader;

    private int _vertexArrayObject;
    private int _vertexBufferObject;
    private int _elementBufferObject;

    private float[] _vertices;
    private uint[] _indices;


    private MockTriangle(IPrimitive triangle, IShader shader)
    {
        _triangle = triangle;
        _shader = shader;
    }

    public static MockTriangle Create(IShader shader, float[] vert)
    {
        return new MockTriangle(Triangle.Create(vert), shader);
    }

    [Obsolete("Use constructor with shader instead.")]
    public static MockTriangle Create(string vertexSource, string fragmentSource, float[] vert)
    {
        var quad = Triangle.Create(vert);
        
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
        return new MockTriangle(quad, shader);
    }

    public void BindShader(IShader shader) => _shader = shader;

    public uint[] GetIndexes() => _triangle.GetIndexes();

    public float[] GetVertices() => _triangle.GetVertices();

    public int ShaderHandler() => _shader.Handle();

    public void Ready()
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

        _vertices = [.. verticesList];
        _indices = [.. indexesList];

        _vertexBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, _vertexBufferObject);
        GL.BufferData(BufferTarget.ArrayBuffer, _vertices.Length * sizeof(float), _vertices, 
                      BufferUsageHint.StaticDraw);

        _vertexArrayObject = GL.GenVertexArray();
        GL.BindVertexArray(_vertexArrayObject);
        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);

        _elementBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ElementArrayBuffer, _elementBufferObject);
        GL.BufferData(BufferTarget.ElementArrayBuffer, _indices.Length * sizeof(uint), _indices, BufferUsageHint.StaticDraw);

        GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        GL.BindVertexArray(0);
    }

    public void Render()
    {
        UseShader(_vertexArrayObject, _vertexBufferObject);
        GL.DrawElements(PrimitiveType.Triangles, _indices!.Length, DrawElementsType.UnsignedInt, 0);
    }

    public void UseShader() => _shader.Use();

    public void UseShader(int vao, int vbo) => _shader.Use(vao, vbo);
}