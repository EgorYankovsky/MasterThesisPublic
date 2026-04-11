using System.IO;
using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;

namespace Desktop.Core.Shaders;

public abstract class GLSLShader : IShader, IDisposable
{
    protected readonly int handle;

    protected readonly Dictionary<string, int> _uniformLocations;

    private readonly int _vertexShader;

    private readonly int _fragmentShader;

    protected bool disposedValue = false;

    protected GLSLShader()
    {
        _uniformLocations = [];
    }

    protected GLSLShader(string vertexPath, string fragmentPath)
    {
        // Read shaders.
        string vertexShaderSource = File.ReadAllText(vertexPath);
        string fragmentShaderSource = File.ReadAllText(fragmentPath);
        
        // Bind vertex shader and GLSL code.
        _vertexShader = GL.CreateShader(ShaderType.VertexShader);
        GL.ShaderSource(_vertexShader, vertexShaderSource);
        _fragmentShader = GL.CreateShader(ShaderType.FragmentShader);
        GL.ShaderSource(_fragmentShader, fragmentShaderSource);

        Compile();

        handle = GL.CreateProgram();

        GL.AttachShader(handle, _vertexShader);
        GL.AttachShader(handle, _fragmentShader);

        GL.LinkProgram(handle);

        GL.GetProgram(handle, GetProgramParameterName.LinkStatus, out int success);
        if (success == 0)
        {
            string infoLog = GL.GetProgramInfoLog(handle);
            Console.WriteLine(infoLog);
        }
        
        // Detach shaders, because they've binded.
        GL.DetachShader(handle, _vertexShader);
        GL.DetachShader(handle, _fragmentShader);
        GL.DeleteShader(_fragmentShader);
        GL.DeleteShader(_vertexShader);

        // Get all uniform variables in shader.
        GL.GetProgram(handle, GetProgramParameterName.ActiveUniforms, out var numberOfUniforms);
        _uniformLocations = [];

        for (int i = 0; i < numberOfUniforms; ++i)
        {
            var key = GL.GetActiveUniform(handle, i, out _, out _);
            var location = GL.GetUniformLocation(handle, key);
            _uniformLocations.Add(key, location);
        }
    }

    public bool Compile()
    {
        GL.CompileShader(_vertexShader);
        GL.GetShader(_vertexShader, ShaderParameter.CompileStatus, out int successV);
        if (successV == 0)
        {
            string info = GL.GetShaderInfoLog(_vertexShader);
            Console.WriteLine(info);
        }

        GL.CompileShader(_fragmentShader);

        GL.GetShader(_fragmentShader, ShaderParameter.CompileStatus, out int successF);
        if (successF == 0)
        {
            string infoLog = GL.GetShaderInfoLog(_fragmentShader);
            Console.WriteLine(infoLog);
        }
        return successF * successV == 1;
    }

    public int GetAttribLocation(string attribName) => GL.GetAttribLocation(handle, attribName);

    protected virtual void Dispose(bool disposing)
    {
        if (!disposedValue)
        {
            GL.DeleteProgram(handle);
            disposedValue = true;
        }
    }

    public void Dispose()
    {
        Dispose(true);
        GC.SuppressFinalize(this);
    }

    public int Handle() => handle;

    public void SetFloat(string name, float data)
    {
        GL.UseProgram(handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetInt(string name, int data)
    {
        GL.UseProgram(handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetMatrix4(string name, Matrix4 data)
    {
        GL.UseProgram(handle);
        GL.UniformMatrix4(_uniformLocations[name], true, ref data);
    }

    public void SetVector3(string name, Vector3 data)
    {
        GL.UseProgram(handle);
        GL.Uniform3(_uniformLocations[name], data);
    }

    [Obsolete("Use with vao, vbo instead.")]
    public abstract void Use();

    public abstract void Use(int vao, int vbo);
}