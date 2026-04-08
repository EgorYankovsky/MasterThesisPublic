using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Shapes;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class GPUOpenGLRenderingService : IRenderService
{
    private const string _vertexSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\shader.vert";
    private const string _fragmentSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\shader.frag";

    private int _elementBufferObject;

    private int _vertexBufferObject;

    private int _vertexArrayObject;

    private float _time = 0.0F;

    private uint[] _indices = 
    [
        0, 1, 3,
        1, 2, 3
    ];

    private float[]? _vertices;

    private float[] _verticesColor =
    [
        // positions        // colors
        0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
       -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
        0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
    ];

    private Shader? _shader;

    public void OnReady()
    {
        //uint[] indices = 
        //[
        //    0, 1, 3,
        //    1, 2, 3
        //];


        float[] vrts = [-0.5f, -0.5f, 0.0f, 
                         0.5f, -0.5f, 0.0f,
                         0.5f,  0.5f, 0.0f,
                        -0.5f,  0.5f, 0.0f];
        //var trngl = Triangle.Create(vrts);
        //_vertices = trngl.GetVertices();


        GL.ClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        _vertexBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, _vertexBufferObject);
        //GL.BufferData(BufferTarget.ArrayBuffer, _vertices.Length * sizeof(float), _vertices, BufferUsageHint.StaticDraw);
        GL.BufferData(BufferTarget.ArrayBuffer, vrts.Length * sizeof(float), vrts, BufferUsageHint.StaticDraw);
        //GL.BufferData(BufferTarget.ArrayBuffer, _verticesColor.Length * sizeof(float), _verticesColor, BufferUsageHint.StaticDraw);

        _vertexArrayObject = GL.GenVertexArray();
        GL.BindVertexArray(_vertexArrayObject);


        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);

        _elementBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ElementArrayBuffer, _elementBufferObject);
        GL.BufferData(BufferTarget.ElementArrayBuffer, _indices.Length * sizeof(uint), _indices, BufferUsageHint.StaticDraw);


        _shader = new Shader(_vertexSource, _fragmentSource);

        _shader.Use();
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);

        var transform = Matrix4.Identity;

        transform *= Matrix4.CreateRotationZ(MathHelper.DegreesToRadians(25.0f));
        transform *= Matrix4.CreateScale(1.1f);
        transform *= Matrix4.CreateTranslation(0.1f, 0.1f, 0.1f);

        _shader!.Use();

        _shader.SetMatrix4("transform", transform);

        _time += 5e-2f;
        float green = 0.5F * MathF.Sin(_time) + 0.5F;
        float s = 0.5f * MathF.Sqrt(2);
        //float v = 0.5F * MathF.Cos(_time) + 0.5F;
        float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));
        
        
        
        int vertexColorLocation = GL.GetUniformLocation(_shader.Handle, "ourColor");
        GL.Uniform4(vertexColorLocation, red, 0.0f, 0.0f, 1.0f);

        GL.BindVertexArray(_vertexArrayObject);
        //GL.DrawArrays(PrimitiveType.Triangles, 0, 3);
        GL.DrawElements(PrimitiveType.Triangles, _indices.Length, DrawElementsType.UnsignedInt, 0);
    }

    public void OnUnload()
    {
        GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        GL.BindVertexArray(0);
        GL.UseProgram(0);
        // Delete all the resources.
        GL.DeleteBuffer(_vertexBufferObject);
        GL.DeleteVertexArray(_vertexArrayObject);
        GL.DeleteProgram(_shader.Handle);
        _shader.Dispose();
    }
}