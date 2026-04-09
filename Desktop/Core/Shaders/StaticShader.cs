using System.IO;
using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;

namespace Desktop.Core.Shaders;

public class StaticShader : IDisposable, IShader
{
    public readonly int Handle;

    private readonly Dictionary<string, int> _uniformLocations;

    private string _vertexShaderSource;
    private string _fragmentShaderSource;

    private int VertexShader;

    private int FragmentShader;
        
    private bool disposedValue = false;


    public StaticShader(string vertexPath, string fragmentPath)
    {
        // Read shaders.
        _vertexShaderSource = File.ReadAllText(vertexPath);
        _fragmentShaderSource = File.ReadAllText(fragmentPath);
        
        // Bind vertex shader and GLSL code.
        VertexShader = GL.CreateShader(ShaderType.VertexShader);
        GL.ShaderSource(VertexShader, _vertexShaderSource);
        FragmentShader = GL.CreateShader(ShaderType.FragmentShader);
        GL.ShaderSource(FragmentShader, _fragmentShaderSource);

        Compile();

        Handle = GL.CreateProgram();

        GL.AttachShader(Handle, VertexShader);
        GL.AttachShader(Handle, FragmentShader);

        GL.LinkProgram(Handle);

        GL.GetProgram(Handle, GetProgramParameterName.LinkStatus, out int success);
        if (success == 0)
        {
            string infoLog = GL.GetProgramInfoLog(Handle);
            Console.WriteLine(infoLog);
        }
        
        // Detach shaders, because they've binded.
        GL.DetachShader(Handle, VertexShader);
        GL.DetachShader(Handle, FragmentShader);
        GL.DeleteShader(FragmentShader);
        GL.DeleteShader(VertexShader);

        // Get all uniform variables in shader.
        GL.GetProgram(Handle, GetProgramParameterName.ActiveUniforms, out var numberOfUniforms);
        _uniformLocations = [];

        for (int i = 0; i < numberOfUniforms; ++i)
        {
            var key = GL.GetActiveUniform(Handle, i, out _, out _);
            var location = GL.GetUniformLocation(Handle, key);
            _uniformLocations.Add(key, location);
        }
    }

    public bool Compile()
    {
        GL.CompileShader(VertexShader);
        GL.GetShader(VertexShader, ShaderParameter.CompileStatus, out int successV);
        if (successV == 0)
        {
            string info = GL.GetShaderInfoLog(VertexShader);
            Console.WriteLine(info);
        }

        GL.CompileShader(FragmentShader);

        GL.GetShader(FragmentShader, ShaderParameter.CompileStatus, out int successF);
        if (successF == 0)
        {
            string infoLog = GL.GetShaderInfoLog(FragmentShader);
            Console.WriteLine(infoLog);
        }
        return successF * successV == 1;
    }

    private static void LinkProgram(int program)
    {
        GL.LinkProgram(program);
        GL.GetProgram(program, GetProgramParameterName.LinkStatus, out var code);
        if (code != (int)All.True)
        {
            throw new Exception($"Error occurred whilst linking Program({program})");
        }
    }

    [Obsolete("Use with vao, vbo instead.")]
    public void Use()
    {
        GL.UseProgram(Handle);
    }

    public void Use(int vao, int vbo)
    {
        GL.UseProgram(Handle);
        GL.BindVertexArray(vao);
    }

    public int GetAttribLocation(string attribName) => GL.GetAttribLocation(Handle, attribName);


    public void SetInt(string name, int data)
    {
        GL.UseProgram(Handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetFloat(string name, float data)
    {
        GL.UseProgram(Handle);
        GL.Uniform1(_uniformLocations[name], data);
    }

    public void SetMatrix4(string name, Matrix4 data)
    {
        GL.UseProgram(Handle);
        GL.UniformMatrix4(_uniformLocations[name], true, ref data);
    }

    public void SetVector3(string name, Vector3 data)
    {
        GL.UseProgram(Handle);
        GL.Uniform3(_uniformLocations[name], data);
    }

    protected virtual void Dispose(bool disposing)
    {
        if (!disposedValue)
        {
            GL.DeleteProgram(Handle);
            disposedValue = true;
        }
    }

    public void Dispose()
    {
        Dispose(true);
        GC.SuppressFinalize(this);
    }

    int IShader.Handle() => Handle;

    ~StaticShader()
    {
         if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}