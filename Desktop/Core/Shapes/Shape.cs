using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core.Shapes;

public abstract class Shape(IShader shader) : IShape
{
    private IShader _shader = shader;

    protected int vertexArrayObject;
    protected int vertexBufferObject;
    protected int elementBufferObject;

    protected float[]? vertices;
    protected uint[]? indices;

    public void BindShader(IShader shader) => _shader = shader;

    public abstract uint[] GetIndexes();

    public abstract float[] GetVertices();

    public virtual void Ready()
    {
        vertexBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, vertexBufferObject);
        GL.BufferData(BufferTarget.ArrayBuffer, vertices!.Length * sizeof(float), vertices, 
                      BufferUsageHint.StaticDraw);

        vertexArrayObject = GL.GenVertexArray();
        GL.BindVertexArray(vertexArrayObject);
        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);

        elementBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ElementArrayBuffer, elementBufferObject);
        GL.BufferData(BufferTarget.ElementArrayBuffer, indices!.Length * sizeof(uint), indices, BufferUsageHint.StaticDraw);

        GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        GL.BindVertexArray(0);
    }

    public void Render()
    {
        UseShader(vertexArrayObject, vertexBufferObject);
        GL.DrawElements(PrimitiveType.Triangles, indices!.Length, DrawElementsType.UnsignedInt, 0);
    }

    public int ShaderHandler() => _shader.Handle();


    public void Unload()
    {
        GL.DeleteBuffer(vertexBufferObject);
        GL.DeleteVertexArray(vertexArrayObject);    
    }

    public void UseShader() => _shader.Use();


    public void UseShader(int vao, int vbo) => _shader.Use(vao, vbo);

}