using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Shapes;
using OpenTK.Graphics.OpenGL;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class GPUOpenGLRenderingService : IRenderService
{
    private const string _vertexSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\shader.vert";
    private const string _fragmentSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\shader.frag";

    private int _vertexBufferObject;

    private int _vertexArrayObject;

    private float[]? _vertices;

    private Shader? _shader;

    public void OnReady()
    {
        float[] vrts = [0.0f, 0.0f, 0.0f, 
                        0.4f, 0.0f, 0.0f,
                        0.0f, 0.9f, 0.0f];
        var trngl = Triangle.Create(vrts);
        _vertices = trngl.GetVertices();

        GL.ClearColor(0.9f, 0.1f, 0.3f, 1.0f);
        _vertexBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, _vertexBufferObject);
        GL.BufferData(BufferTarget.ArrayBuffer, _vertices.Length * sizeof(float), _vertices, BufferUsageHint.StaticDraw);
    
        _vertexArrayObject = GL.GenVertexArray();
        GL.BindVertexArray(_vertexArrayObject);

        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);
        _shader = new Shader(_vertexSource, _fragmentSource);

        _shader.Use();
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);
        _shader!.Use();
        GL.BindVertexArray(_vertexArrayObject);
        GL.DrawArrays(PrimitiveType.Triangles, 0, 3);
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