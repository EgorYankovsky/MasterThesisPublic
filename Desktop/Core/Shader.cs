using System.IO;
using OpenTK.Graphics.OpenGL;

namespace Desktop.Core;

public class Shader : IDisposable
{
    private readonly string _vertexPath;
    private readonly string _fragmentPath;


    private string _vertexShaderSource;
    private string _fragmentShaderSource;

    private int VertexShader;

    private int FragmentShader;
        
    private int _handle;
    public int Handle => _handle;

    private bool disposedValue = false;


    public Shader(string vertexPath, string fragmentPath)
    {
        _vertexPath = vertexPath;
        _fragmentPath = fragmentPath;
        _vertexShaderSource = File.ReadAllText(_vertexPath);
        _fragmentShaderSource = File.ReadAllText(_fragmentPath);
        VertexShader = GL.CreateShader(ShaderType.VertexShader);
        GL.ShaderSource(VertexShader, _vertexShaderSource);
        _fragmentShaderSource = File.ReadAllText(_fragmentPath);
        FragmentShader = GL.CreateShader(ShaderType.FragmentShader);
        GL.ShaderSource(FragmentShader, _fragmentShaderSource);

        Compile();

        _handle = GL.CreateProgram();

        GL.AttachShader(Handle, VertexShader);
        GL.AttachShader(Handle, FragmentShader);

        GL.LinkProgram(Handle);

        GL.GetProgram(Handle, GetProgramParameterName.LinkStatus, out int success);
        if (success == 0)
        {
            string infoLog = GL.GetProgramInfoLog(Handle);
            Console.WriteLine(infoLog);
        }
        
        GL.DetachShader(Handle, VertexShader);
        GL.DetachShader(Handle, FragmentShader);
        GL.DeleteShader(FragmentShader);
        GL.DeleteShader(VertexShader);
    }

    private bool Compile()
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

    public void Use()
    {
        GL.UseProgram(Handle);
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

    ~Shader()
    {
         if (disposedValue == false)
        {
            Console.WriteLine("GPU Resource leak! Did you forget to call Dispose()?");
        }
    }
}